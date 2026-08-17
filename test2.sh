#!/bin/bash
rm -f database.txt

# 7 komuves
./gowest -a komuves K1 30 111111111 > /dev/null
./gowest -a komuves K2 31 111111112 > /dev/null
./gowest -a komuves K3 32 111111113 > /dev/null
./gowest -a komuves K4 33 111111114 > /dev/null
./gowest -a komuves K5 34 111111115 > /dev/null
./gowest -a komuves K6 35 111111116 > /dev/null
./gowest -a komuves K7 36 111111117 > /dev/null

# 4 burkolo
./gowest -a burkolo B1 28 333333331 > /dev/null
./gowest -a burkolo B2 29 333333332 > /dev/null
./gowest -a burkolo B3 30 333333333 > /dev/null
./gowest -a burkolo B4 31 333333334 > /dev/null

# néhány extra
./gowest -a acs A1 25 222222221 > /dev/null
./gowest -a programozo P1 26 444444441 > /dev/null
