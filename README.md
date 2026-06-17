# C++ Exam Solutions — Computing for Finance: C++ (MATH97112 / MATH70112)

My worked solutions to past and mock exam papers for the **Computing in Finance: C++** module
(Imperial College London, MSc). Each file is a single, self-contained `.cpp` that
compiles standalone.

These are my own solutions, written for revision.

## Contents

| File | Topics |
|------|--------|
| [`solutions/2023.cpp`](solutions/2023.cpp) | Operator-overloaded `complex` class; numerical integration hierarchy (trapezoidal / midpoint / Simpson) via an abstract `Integrator` base; secant root-finding; a `BankAccount` exercise |
| [`solutions/2023_resit.cpp`](solutions/2023_resit.cpp) | Templated `TopOfBook` order-book structure; template programming |
| [`solutions/2024.cpp`](solutions/2024.cpp) | Instrumented `MyNumber` / `MyMatrix` templates (static operation counters); `fraction` class; FIFO/LIFO P&L accounting with a polymorphic `AccountingMethod` |
| [`solutions/2024_resit.cpp`](solutions/2024_resit.cpp) | Templated `Matrix` with Newton-style solves; distribution class hierarchy (normal / exponential / Pareto); base/derived polymorphism; bond pricing |
| [`solutions/2025.cpp`](solutions/2025.cpp) | Templated `Matrix` with LU decomposition; Newton's method; Monte Carlo pricing |
| [`solutions/mock_exam.cpp`](solutions/mock_exam.cpp) | Linear congruential generator + random-walk/process generators; `Bond` pricing with the secant method; a `QObj` template task |

## Building

```bash
clang++ -std=c++17 -O2 solutions/2025.cpp -o 2025 && ./2025
# or
g++ -std=c++17 -O2 solutions/2024.cpp -o 2024 && ./2024
```


## License

[MIT](LICENSE).
