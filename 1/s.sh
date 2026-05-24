#!/bin/bash
#Компиляция файлов

gcc -o mtx matrix.c funcMatrix.c
valgrind ./mtx

