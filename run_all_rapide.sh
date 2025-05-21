#!/bin/bash

for img in images/*.{jpg,jpeg}; do
    echo "------------------- Décodage de $img... -------------------"
    ./jpeg2ppm -r "$img"
done
