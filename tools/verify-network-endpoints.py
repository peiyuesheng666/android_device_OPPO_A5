#!/usr/bin/env python3
"""Probe PBAM00's configured endpoints from the host; never change clocks/devices.

Uses direct HTTP(S) GETs, default TLS certificate validation, and a real NTP
UDP exchange. Successful host results do not establish Android runtime success.
"""
import argparse
import datetime
import http.client
import json
from pathlib import Path
import socket
import struct
import time
from urllib.parse import urlsplit
import xml.etree.ElementTree as ET


NTP_EPOCH = 2208988800
DEVICE = Path(__file__).resolve().parents[1]


def probe_http(url, timeout):
    parsed = urlsplit(url)
    connection_type = (http.client.HTTPSConnection if parsed.scheme == "https"
                       else http.client.HTTPConnection)
    connection = connection_type(parsed.hostname, parsed.port, timeout=timeout)
    result = {"url": url, "ok": False}
    try:
        connection.connect()
        result["remote"] = connection.sock.getpeername()[0]
        if parsed.scheme == "https":
            result["tls_protocol"] = connection.sock.version()
            result["tls_certificate_verified"] = True
        connection.request("GET", parsed.path or "/", headers={"Connection": "close"})
        response = connection.getresponse()
        content = response.read(4097)
        result.update(status=response.status, bytes=len(content),
                      redirect=response.getheader("Location"),
                      ok=response.status == 204 and not content)
    except (OSError, http.client.HTTPException) as error:
        result["error"] = str(error)
    finally:
        connection.close()
    return result


def probe_ntp(uri, timeout):
    parsed = urlsplit(uri)
    result = {"uri": uri, "ok": False, "attempts": []}
    try:
        addresses = socket.getaddrinfo(parsed.hostname, parsed.port or 123,
                                       type=socket.SOCK_DGRAM)
    except OSError as error:
        result["error"] = str(error)
        return result
    # Limit a failed host-network check; don't hammer all members of a server pool.
    for family, socktype, protocol, _, address in addresses[:4]:
        attempt = {"remote": address[0]}
        with socket.socket(family, socktype, protocol) as connection:
            connection.settimeout(timeout)
            try:
                connection.connect(address)
                now = time.time() + NTP_EPOCH
                seconds = int(now)
                fraction = int((now - seconds) * (1 << 32))
                packet = bytearray(48)
                packet[0] = 0x23  # LI=0, NTPv4, client mode.
                packet[40:48] = struct.pack("!II", seconds, fraction)
                started = time.monotonic()
                connection.send(packet)
                reply = connection.recv(4096)
                attempt["round_trip_ms"] = round((time.monotonic() - started) * 1000, 3)
                if len(reply) < 48:
                    raise ValueError("NTP reply shorter than 48 bytes")
                leap, version, mode = reply[0] >> 6, (reply[0] >> 3) & 7, reply[0] & 7
                if leap == 3 or version not in (3, 4) or mode != 4:
                    raise ValueError("NTP response not from a synchronized v3/v4 server")
                if not 1 <= reply[1] <= 15:
                    raise ValueError("NTP stratum invalid or kiss-of-death response")
                if reply[24:32] != packet[40:48]:
                    raise ValueError("NTP response origin does not match request")
                seconds, fraction = struct.unpack("!II", reply[40:48])
                if not seconds:
                    raise ValueError("NTP transmit timestamp missing")
                timestamp = seconds - NTP_EPOCH + fraction / (1 << 32)
                attempt.update(version=version, stratum=reply[1],
                               server_utc=datetime.datetime.fromtimestamp(
                                   timestamp, datetime.timezone.utc).isoformat())
                result["ok"] = True
            except (OSError, ValueError) as error:
                attempt["error"] = str(error)
        result["attempts"].append(attempt)
        if result["ok"]:
            break
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--timeout", type=float, default=5)
    args = parser.parse_args()
    framework = ET.parse(DEVICE / "configs/overlay-source/frameworks/base/core/res/res/values/config.xml")
    network = ET.parse(DEVICE / "overlay/NetworkStackResOverlayPBAM00/res/values/config.xml")
    urls = list(dict.fromkeys(node.text for node in network.iter()
                             if node.text and node.text.startswith(("http://", "https://"))))
    ntp_uris = [node.text for node in framework.findall(
        ".//string-array[@name='config_ntpServers']/item")]
    results = {
        "observed_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "scope": "host-only; direct requests; no Android/device verification",
        "http": [probe_http(url, args.timeout) for url in urls],
        "ntp": [probe_ntp(uri, args.timeout) for uri in ntp_uris],
    }
    print(json.dumps(results, indent=2))
    return 0 if all(result["ok"] for result in results["http"] + results["ntp"]) else 1


if __name__ == "__main__":
    raise SystemExit(main())
