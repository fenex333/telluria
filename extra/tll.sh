#!/bin/sh

: "${TLL_OS:=$(uname -o)}"
: "${TLL_ARCH:=$(uname -m)}"

tll $1   -o $1.s -ios-main.tel
as  $1.s -o $1.o
ld  $1.o -o $2
rm $1.o $1.s
