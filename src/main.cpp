#include <iostream>
#include <vector>
#include <iomanip>
#include "LinearSystemSolver.h"
#include "ReportGenerator.h"

using namespace std;

int main() {
    cout << "=== Решение системы линейных уравнений ===\n" << endl;
    
    // Исходная система из варианта
    vector<vector<double>> A = {
        {4, -1, 3},
        {2, 2, -1},
        {1, 1, 1}
    };
    
    vector<double> b = {12, 4, 6};
    
    // Точное решение (из условия)
    vector<double> exactSolution = {22.0/15, 28.0/15, 8.0/3};
    
    // Создаем решатель
    LinearSystemSolver solver(A, b);
    
    cout << "Исходная система:" << endl;
    solver.printSystem();
    
    cout << "\nТочное решение: x1 = " << exactSolution[0] 
         << ", x2 = " << exactSolution[1] 
         << ", x3 = " << exactSolution[2] << endl;
    
    // Решаем разными методами
    vector<string> methodNames;
    vector<MethodResult> results;
    
    cout << "\n--- Решение методом Гаусса ---" << endl;
    try {
        MethodResult gaussResult = solver.gaussMethod(exactSolution);
        methodNames.push_back("Метод Гаусса");
        results.push_back(gaussResult);
        
        cout << "Решение: x1 = " << gaussResult.solution[0]
             << ", x2 = " << gaussResult.solution[1]
             << ", x3 = " << gaussResult.solution[2] << endl;
        cout << "Итерации: " << gaussResult.iterations << endl;
        cout << "Невязка: " << scientific << gaussResult.residual << endl;
        cout << "Погрешность: " << scientific << gaussResult.error << endl;
        cout << "Время: " << fixed << setprecision(3) << gaussResult.computationTime << " мс" << endl;
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    
    cout << "\n--- Решение методом Гаусса-Зейделя ---" << endl;
    MethodResult seidelResult = solver.gaussSeidelMethod(exactSolution, 1e-6);
    methodNames.push_back("Гаусса-Зейделя");
    results.push_back(seidelResult);
    
    cout << "Решение: x1 = " << seidelResult.solution[0]
         << ", x2 = " << seidelResult.solution[1]
         << ", x3 = " << seidelResult.solution[2] << endl;
    cout << "Итерации: " << seidelResult.iterations << endl;
    cout << "Невязка: " << scientific << seidelResult.residual << endl;
    cout << "Погрешность: " << scientific << seidelResult.error << endl;
    cout << "Время: " << fixed << setprecision(3) << seidelResult.computationTime << " мс" << endl;
    
    cout << "\n--- Решение методом Якоби ---" << endl;
    MethodResult jacobiResult = solver.jacobiMethod(exactSolution, 1e-6);
    methodNames.push_back("Метод Якоби");
    results.push_back(jacobiResult);
    
    cout << "Решение: x1 = " << jacobiResult.solution[0]
         << ", x2 = " << jacobiResult.solution[1]
         << ", x3 = " << jacobiResult.solution[2] << endl;
    cout << "Итерации: " << jacobiResult.iterations << endl;
    cout << "Невязка: " << scientific << jacobiResult.residual << endl;
    cout << "Погрешность: " << scientific << jacobiResult.error << endl;
    cout << "Время: " << fixed << setprecision(3) << jacobiResult.computationTime << " мс" << endl;
    
    // Генерируем отчеты
    ReportGenerator reporter(methodNames, results, exactSolution, A, b);
    reporter.printConsoleReport();
    reporter.generateHTMLReport();
    reporter.generateCSVReport();
    
    // Анализ вычислительной сложности
    cout << "\n=== Анализ вычислительной сложности ===" << endl;
    cout << "Метод Гаусса: O(n³) = O(" << A.size() << "³) = O(" 
         << A.size() * A.size() * A.size() << ") операций" << endl;
    cout << "Метод Гаусса-Зейделя: O(n²) на итерацию = O(" 
         << A.size() * A.size() << ") операций за итерацию" << endl;
    cout << "Метод Якоби: O(n²) на итерацию = O(" 
         << A.size() * A.size() << ") операций за итерацию" << endl;
    
    return 0;
}