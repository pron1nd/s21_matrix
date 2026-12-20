# s21_matrix

Библиотека на C для работы с матрицами вещественных чисел: создание, арифметика, транспонирование, определитель, алгебраические дополнения и обратная матрица.

![Language](https://img.shields.io/badge/C-C11-00599C) ![Tests](https://img.shields.io/badge/unit--tests-68-green) ![Coverage](https://img.shields.io/badge/coverage-XX%25-brightgreen)

## Структура

```c
typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix_t;
```

Память под строки матрицы выделяется динамически и освобождается через `s21_remove_matrix`.

## Что реализовано

| Функция | Что делает |
|---|---|
| `s21_create_matrix` / `s21_remove_matrix` | Создание и освобождение матрицы |
| `s21_eq_matrix` | Сравнение с точностью 1e-7 (возвращает `1` или `0`) |
| `s21_sum_matrix` / `s21_sub_matrix` | Сложение и вычитание |
| `s21_mult_number` | Умножение на число |
| `s21_mult_matrix` | Умножение матриц |
| `s21_transpose` | Транспонирование |
| `s21_calc_complements` | Матрица алгебраических дополнений |
| `s21_determinant` | Определитель |
| `s21_inverse_matrix` | Обратная матрица |

Коды возврата (`s21_status_t`): `OK = 0`, `INCORRECT = 1` (некорректная матрица), `CALC_ERROR = 2` (несовпадение размеров, вырожденная матрица и т. п.).

## Как это сделано

- **Определитель** считается рекурсивно разложением по первой строке через миноры (`s21_get_minor_matrix`). Для 1×1 и 2×2 используются прямые формулы.
- **Обратная матрица** = транспонированная матрица алгебраических дополнений × (1 / det). При `det = 0` функция возвращает `CALC_ERROR`.
- **Память:** временные матрицы (миноры, дополнения, транспонированная) освобождаются во всех ветках, в том числе при ошибке посередине вычисления.

## Сборка и запуск

Требуется: `gcc`, `make`, [Check](https://libcheck.github.io/check/), `lcov`.

```bash
cd src
make              # статическая библиотека s21_matrix.a
make test         # собрать тесты (68 unit-тестов на Check)
./test            # запустить тесты
make gcov_report  # HTML-отчёт о покрытии: src/report/index.html
make clean
```

Флаги: `-Wall -Wextra -Werror -std=c11`.

## Пример

```c
#include "s21_matrix.h"

matrix_t A, inv;
s21_create_matrix(3, 3, &A);
/* ... заполнить A ... */
if (s21_inverse_matrix(&A, &inv) == OK) {
  /* inv содержит A^-1 */
  s21_remove_matrix(&inv);
}
s21_remove_matrix(&A);
```

---
Проект выполнен в рамках обучения в «Школе 21».
