#!/bin/bash

# Функция для запуска тестов
run_test() {
    local sched="$1"
    local collapse="$2"
    
    echo "=========================================="
    echo "Тестируем: $collapse schedule($sched)"
    echo "=========================================="
    
    # Меняем код в файле my_test.cpp (предполагается, что там есть строка #pragma omp parallel for...)
    # Используем sed для замены строки
    if [ "$collapse" == "collapse(2)" ]; then
        sed -i "s|^#pragma omp parallel for.*|#pragma omp parallel for collapse(2) schedule($sched)|" my_test.cpp
    else
        sed -i "s|^#pragma omp parallel for.*|#pragma omp parallel for schedule($sched)|" my_test.cpp
    fi

    # Компиляция
    g++ -fopenmp -O3 my_test.cpp -o my_test -I/usr/local/include -L/usr/local/lib -lminirt

    # Запуск для 1, 2, 4, 8 потоков
    for threads in 1 2 4 8; do
        echo -n "Потоков $threads: "
        OMP_NUM_THREADS=$threads ./my_test | grep "Время рендеринга"
    done
    echo ""
}

# Запускаем все 12 вариантов
run_test "static" ""
run_test "static, 1" ""
run_test "dynamic, 1" ""
run_test "dynamic, 16" ""
run_test "guided" ""
run_test "guided, 16" ""

run_test "static" "collapse(2)"
run_test "static, 1" "collapse(2)"
run_test "dynamic, 1" "collapse(2)"
run_test "dynamic, 16" "collapse(2)"
run_test "guided" "collapse(2)"
run_test "guided, 16" "collapse(2)"