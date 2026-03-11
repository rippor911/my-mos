#!/bin/bash
#First you can use grep (-n) to find the number of lines of string.
#Then you can use awk to separate the answeri.
touch search_tmp_114514
grep -n $2 $1 > search_tmp_114514
awk -F ':' '{print $1}' search_tmp_114514 > $3
rm search_tmp_114514
