#!/bin/bash
rm -f database.txt

# 3 komuves
./gowest -a komuves K1 30 111111111 > /dev/null
./gowest -a komuves K2 31 111111112 > /dev/null
./gowest -a komuves K3 32 111111113 > /dev/null

# 2 acs
./gowest -a acs A1 28 222222221 > /dev/null
./gowest -a acs A2 29 222222222 > /dev/null

# 1 burkolo
./gowest -a burkolo B1 27 333333331 > /dev/null

# 0 programozo