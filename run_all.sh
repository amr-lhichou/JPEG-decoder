#!/bin/bash

for img in images/*.{jpg,jpeg}; do
    if [[ $img != "images/biiiiiig.jpg" &&  $img != "images/complexite.jpeg" ]]; then
        echo "------------------- Décodage de $img... -------------------"
        ./jpeg2ppm "$img"
    fi
done

for img in images/biiiiiig.jpg images/complexite.jpeg; do
    echo "------------------- Décodage de $img... -------------------"
    ./jpeg2ppm "$img"
done