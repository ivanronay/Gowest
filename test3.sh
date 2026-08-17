#!/bin/bash
rm -f database.txt

# 10 komuves
./gowest -a komuves K1 30 111111111 > /dev/null
./gowest -a komuves K2 31 111111112 > /dev/null
./gowest -a komuves K3 32 111111113 > /dev/null
./gowest -a komuves K4 33 111111114 > /dev/null
./gowest -a komuves K5 34 111111115 > /dev/null
./gowest -a komuves K6 35 111111116 > /dev/null
./gowest -a komuves K7 36 111111117 > /dev/null
./gowest -a komuves K8 37 111111118 > /dev/null
./gowest -a komuves K9 38 111111119 > /dev/null
./gowest -a komuves K10 39 111111120 > /dev/null

# 8 acs
./gowest -a acs A1 25 222222221 > /dev/null
./gowest -a acs A2 26 222222222 > /dev/null
./gowest -a acs A3 27 222222223 > /dev/null
./gowest -a acs A4 28 222222224 > /dev/null
./gowest -a acs A5 29 222222225 > /dev/null
./gowest -a acs A6 30 222222226 > /dev/null
./gowest -a acs A7 31 222222227 > /dev/null
./gowest -a acs A8 32 222222228 > /dev/null

# néhány extra
./gowest -a burkolo B1 27 333333331 > /dev/null
./gowest -a programozo P1 29 444444441 > /dev/null
