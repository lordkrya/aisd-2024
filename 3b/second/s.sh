#!/bin/bash

cmake . -Bbuild -DSHARED_LIBS=TRUE
cmake --build build --target lab3bdop

