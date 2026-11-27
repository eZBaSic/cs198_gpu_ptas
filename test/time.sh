#!/usr/bin/bash

export TIME='real %es
user %Us
sys  %Ss
ram  %M KB'

/usr/bin/time "$@"