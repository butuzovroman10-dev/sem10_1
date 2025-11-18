#include "LinearSystemSolver.h"
#include <iostream>
#include <cmath>  // Добавьте это
#include <chrono>
#include <algorithm>
#include <stdexcept>

using namespace std;
using namespace std::chrono;

const int MAX_ITER = 1000;

LinearSystemSolver::LinearSystemSolver(const vector<vector<double>>& coeffs, 
                                     const vector<double>& rhs) 
    : A(coeffs), b(rhs), n(coeffs.size()) {
    
    if (A.size() != b.size()) {
        throw invalid_argument("Размеры матрицы и вектора не совпадают");
    }
}

MethodResult LinearSystemSolver::gaussMethod(const vector<double>& exactSolution) {
    auto start = high_resolution_clock::now();
    MethodResult result;
    result.iterations = 0;
    
    vector<vector<double>> augmented = A;
    vector<double> x(n, 0);
    
    // Создаем расширенную матрицу
    for (int i = 0; i < n; i++) {
        augmented[i].push_back(b[i]);
    }
    
    // Прямой ход
    for (int k = 0; k < n; k++) {
        result.iterations++;
        
        // Поиск главного элемента
        int maxRow = k;
        for (int i = k + 1; i < n; i++) {
            if (fabs(augmented[i][k]) > fabs(augmented[maxRow][k])) {
                maxRow = i;
            }
        }
        
        // Перестановка строк
        if (maxRow != k) {
            swap(augmented[k], augmented[maxRow]);
        }
        
        // Проверка на вырожденность
        if (fabs(augmented[k][k]) < 1e-10) {
            throw runtime_error("Матрица вырождена");
        }
        
        // Нормировка и обнуление
        for (int i = k + 1; i < n; i++) {
            double factor = augmented[i][k] / augmented[k][k];
            for (int j = k; j <= n; j++) {
                augmented[i][j] -= factor * augmented[k][j];
            }
        }
    }
    
    // Обратный ход
    for (int i = n - 1; i >= 0; i--) {
        double sum = 0;
        for (int j = i + 1; j < n; j++) {
            sum += augmented[i][j] * x[j];
        }
        x[i] = (augmented[i][n] - sum) / augmented[i][i];
    }
    
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    
    result.solution = x;
    result.residual = calculateResidual(x);
    result.error = calculateError(x, exactSolution);
    result.computationTime = duration.count() / 1000.0; // в миллисекундах
    
    return result;
}

MethodResult LinearSystemSolver::gaussSeidelMethod(const vector<double>& exactSolution, double tolerance) {
    auto start = high_resolution_clock::now();
    MethodResult result;
    result.iterations = 0;
    
    vector<double> x(n, 0);
    vector<double> x_old(n, 0);
    
    if (!isDiagonallyDominant()) {
        cout << "Предупреждение: Матрица не имеет диагонального преобладания" << endl;
    }
    
    while (result.iterations < MAX_ITER) {
        x_old = x;
        
        for (int i = 0; i < n; i++) {
            double sum = 0;
            for (int j = 0; j < n; j++) {
                if (j != i) {
                    sum += A[i][j] * x[j];
                }
            }
            x[i] = (b[i] - sum) / A[i][i];
        }
        
        result.iterations++;
        
        // Проверка сходимости
        double maxDiff = 0;
        for (int i = 0; i < n; i++) {
            maxDiff = max(maxDiff, fabs(x[i] - x_old[i]));
        }
        
        if (maxDiff < tolerance) {
            break;
        }
    }
    
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    
    result.solution = x;
    result.residual = calculateResidual(x);
    result.error = calculateError(x, exactSolution);
    result.computationTime = duration.count() / 1000.0;
    
    return result;
}

MethodResult LinearSystemSolver::jacobiMethod(const vector<double>& exactSolution, double tolerance) {
    auto start = high_resolution_clock::now();
    MethodResult result;
    result.iterations = 0;
    
    vector<double> x(n, 0);
    vector<double> x_new(n, 0);
    
    if (!isDiagonallyDominant()) {
        cout << "Предупреждение: Матрица не имеет диагонального преобладания" << endl;
    }
    
    while (result.iterations < MAX_ITER) {
        for (int i = 0; i < n; i++) {
            double sum = 0;
            for (int j = 0; j < n; j++) {
                if (j != i) {
                    sum += A[i][j] * x[j];
                }
            }
            x_new[i] = (b[i] - sum) / A[i][i];
        }
        
        result.iterations++;
        
        // Проверка сходимости
        double maxDiff = 0;
        for (int i = 0; i < n; i++) {
            maxDiff = max(maxDiff, fabs(x_new[i] - x[i]));
        }
        
        x = x_new;
        
        if (maxDiff < tolerance) {
            break;
        }
    }
    
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    
    result.solution = x;
    result.residual = calculateResidual(x);
    result.error = calculateError(x, exactSolution);
    result.computationTime = duration.count() / 1000.0;
    
    return result;
}

double LinearSystemSolver::calculateResidual(const vector<double>& x) {
    double maxResidual = 0;
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) {
            sum += A[i][j] * x[j];
        }
        double residual = fabs(b[i] - sum);
        maxResidual = max(maxResidual, residual);
    }
    return maxResidual;
}

double LinearSystemSolver::calculateError(const vector<double>& x, const vector<double>& exact) {
    double maxError = 0;
    for (int i = 0; i < n; i++) {
        maxError = max(maxError, fabs(x[i] - exact[i]));
    }
    return maxError;
}

bool LinearSystemSolver::isDiagonallyDominant() {
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) {
            if (j != i) {
                sum += fabs(A[i][j]);
            }
        }
        if (fabs(A[i][i]) <= sum) {
            return false;
        }
    }
    return true;
}

void LinearSystemSolver::printSystem() {
    cout << "Система уравнений:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << A[i][j] << " * x" << j + 1;
            if (j < n - 1) cout << " + ";
        }
        cout << " = " << b[i] << endl;
    }
}