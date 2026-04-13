#!/usr/bin/env bash
set -euo pipefail

CXX="${CXX:-g++}"
CXXFLAGS="${CXXFLAGS:--std=c++17 -Wall -Wextra -pedantic -pthread}"

cd "$(dirname "$0")"

for src in *.cpp; do
    exe="${src%.cpp}"
    echo "== build ${src} =="
    ${CXX} ${CXXFLAGS} "${src}" -o "${exe}"
    echo "== run ${exe} =="
    "./${exe}"
    echo
done

