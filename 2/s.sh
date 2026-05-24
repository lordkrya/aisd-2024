#!/bin/bash
#Сборка проекта

cmake . -Bbuild -DSHARED_LIBS=FALSE -DLIST_QUEUE=FALSE
cmake --build build --target lab3

