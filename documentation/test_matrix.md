
# Application Test Matrix

| Test ID | Component | Test | Expected Result | Actual Result | Status |
|---|---|---|---|---|---|
| T11-01 | TCP | ECHO | Returns input | Pending | Pending |
| T11-02 | TCP | TIME | Returns server time | Pending | Pending |
| T11-03 | TCP | COUNT | Returns character count | Pending | Pending |
| T11-04 | TCP | UPPER | Converts to uppercase | Pending | Pending |
| T11-05 | TCP | Three simultaneous clients | All receive responses | Pending | Pending |
| T11-06 | TCP | Invalid request | Error without crash | Pending | Pending |
| T12-01 | UDP | Five datagrams | Five exchanges | Pending | Pending |
| T12-02 | UDP | Sequence numbers | Correct sequence | Pending | Pending |
| T12-03 | UDP | Timeout | Timeout message | Pending | Pending |
| T13-01 | Wireshark | TCP handshake | SYN, SYN-ACK, ACK | Pending | Pending |
| T13-02 | Wireshark | TCP termination | FIN/ACK evidence | Pending | Pending |
| T13-03 | Wireshark | UDP exchange | Five datagrams visible | Pending | Pending |
| T13-04 | Wireshark | Retransmission/timeout | Evidence if observable | Pending | Pending |
