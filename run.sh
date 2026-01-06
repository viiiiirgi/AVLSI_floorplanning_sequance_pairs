#!/bin/bash
set -e

g++ -std=c++17 -O2 floorplanning_sequence_pairs_ElYazidi_Nicosia.cpp -o floorplan

rm -rf output plots /input/seq_pairs
mkdir -p output plots /input/seq_pairs

echo "No rotation, no soft"
./floorplan --rotate 0 --soft 0

echo "Rotation only"
./floorplan --rotate 1 --soft 0

echo "Rotation + soft"
./floorplan --rotate 1 --soft 1

python3 plotting.py
