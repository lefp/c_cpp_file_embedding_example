#!/bin/bash

ld -r -b binary -o file.txt.o file.txt
gcc main.c file.txt.o
