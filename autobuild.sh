#!/bin/bash


set -x

CURDIR=$(pwd)
BUILD_DIR="${CURDIR}/build"

rm -rf ${BUILD_DIR}/*

cd ${BUILD_DIR} &&
	cmake .. &&
	make
