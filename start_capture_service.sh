#!/bin/bash
set -e

# Build the project
cmake -S ~/Pcap/packet-analyzer/ -B ~/Pcap/packet-analyzer/build/
cmake --build ~/Pcap/packet-analyzer/build --config Release

# Run the resulting binary
~/Pcap/packet-analyzer/build/capture_service/capture_service

