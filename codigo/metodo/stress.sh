#!/usr/bin/env bash
# Stress test
# custo: Segundos
# uso: Achar sozinho a entrada em que a sua solução erra.
# >>>
# sol.cpp = sua solução; bruta.cpp = a óbvia e lenta; gen.py = gera um caso pequeno
g++ -O2 -o sol sol.cpp && g++ -O2 -o bruta bruta.cpp || exit 1
for i in $(seq 1 1000); do
    python3 gen.py "$i" > in.txt         # a semente é o número do teste
    ./sol < in.txt > a.txt || { echo "RE no teste $i"; cat in.txt; exit 1; }
    ./bruta < in.txt > b.txt
    if ! cmp -s a.txt b.txt; then
        echo "DIFERENTE no teste $i"; cat in.txt
        echo "-- sua:";   cat a.txt
        echo "-- bruta:"; cat b.txt
        exit 1
    fi
done
echo "1000 testes iguais"
# <<<
