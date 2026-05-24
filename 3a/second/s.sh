#!/bin/bash

cmake . -Bbuild -DSHARED_LIBS=TRUE -DUSE_ITERATOR=TRUE
cmake --build build --target lab3

