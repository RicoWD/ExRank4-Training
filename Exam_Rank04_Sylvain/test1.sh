#!/usr/bin/env bash

cc microshell_lapinou.c -o microshell
./microshell /bin/ls "|" /usr/bin/grep microshell ";" /bin/echo i love my microshell