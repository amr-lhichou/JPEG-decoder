#!/bin/bash

for img in images/albert.jpg images/bisou.jpeg images/gris.jpg images/horizontal.jpg images/vertical.jpg; do
    echo "----------- Parsing Test : $img -----------"
    ./jpeg2ppm -v $img | head -n -2 > bin/myprog.test
    ./bin/jpeg2blabla -v $img > bin/notmytest.test
    diff -i -w -B -s bin/myprog.test bin/notmytest.test
done

echo "--------------------- End of Tests ---------------------"