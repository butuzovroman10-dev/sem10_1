#include "ReportGenerator.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>  // Добавлен для fabs

using namespace std;

ReportGenerator::ReportGenerator(const vector<string>& methods,
                               const vector<MethodResult>& res,
                               const vector<double>& exact,
                               const vector<vector<double>>& A,
                               const vector<double>& b)
    : methodNames(methods), results(res), exactSolution(exact), matrix(A), vectorB(b) {}

void ReportGenerator::generateHTMLReport() {
    ofstream html("report.html");
    
    html << R"(<!DOCTYPE html>
<html lang='ru'>
<head>
    <meta charset='UTF-8'>
    <title>Отчет по решению СЛАУ</title>
    <script src='https://cdn.jsdelivr.net/npm/chart.js'></script>
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background: #f5f5f5; }
        .container { max-width: 1200px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 0 10px rgba(0,0,0,0.1); }
        .header { text-align: center; background: #2c3e50; color: white; padding: 20px; border-radius: 5px; margin-bottom: 20px; }
        .results { display: flex; flex-wrap: wrap; gap: 20px; margin: 20px 0; }
        .method { border: 1px solid #ddd; padding: 15px; border-radius: 5px; flex: 1; min-width: 300px; background: #f9f9f9; }
        .chart-container { width: 100%; height: 400px; margin: 20px 0; }
        table { width: 100%; border-collapse: collapse; margin: 10px 0; background: white; }
        th, td { border: 1px solid #ddd; padding: 12px; text-align: center; }
        th { background: #34495e; color: white; }
        tr:nth-child(even) { background: #f2f2f2; }
        .highlight { background: #e8f4f8 !important; font-weight: bold; }
        .best { background: #d4edda !important; }
        .warning { background: #fff3cd !important; }
        h2 { color: #2c3e50; border-bottom: 2px solid #3498db; padding-bottom: 10px; }
        .system-info { background: #e8f4f8; padding: 15px; border-radius: 5px; margin: 15px 0; }
    </style>
</head>
<body>
    <div class='container'>
        <div class='header'>
            <h1>Отчет по решению системы линейных уравнений</h1>
            <p>Сравнение методов: Гаусса, Гаусса-Зейделя и Якоби</p>
        </div>
        
        <div class='system-info'>
            <h2>Исходная система</h2>)";
    
    // Вывод системы уравнений
    for (size_t i = 0; i < matrix.size(); i++) {
        html << "<p>";
        for (size_t j = 0; j < matrix[i].size(); j++) {
            html << matrix[i][j] << " × x<sub>" << j+1 << "</sub>";
            if (j < matrix[i].size() - 1) html << " + ";
        }
        html << " = " << vectorB[i] << "</p>";
    }
    
    html << R"(
        </div>
        
        <h2>Сравнение методов</h2>
        )" << generateComparisonTable() << R"(
        
        <h2>Решения</h2>
        )" << generateSolutionTable() << R"(
        
        <div class='results'>
            <div class='chart-container'>
                <canvas id='iterationsChart'></canvas>
            </div>
            <div class='chart-container'>
                <canvas id='residualsChart'></canvas>
            </div>
        </div>
        
        <div class='results'>
            <div class='chart-container'>
                <canvas id='timeChart'></canvas>
            </div>
            <div class='chart-container'>
                <canvas id='errorChart'></canvas>
            </div>
        </div>
        
        <script>
            )" << generateChartData() << R"(
            
            // Создание графиков
            function createChart(ctx, type, data, label) {
                return new Chart(ctx, {
                    type: type,
                    data: data,
                    options: {
                        responsive: true,
                        plugins: {
                            title: {
                                display: true,
                                text: label
                            }
                        }
                    }
                });
            }
            
            // График итераций
            const iterationsCtx = document.getElementById('iterationsChart').getContext('2d');
            createChart(iterationsCtx, 'bar', iterationsData, 'Количество итераций');
            
            // График невязок
            const residualsCtx = document.getElementById('residualsChart').getContext('2d');
            createChart(residualsCtx, 'bar', residualsData, 'Невязка');
            
            // График времени
            const timeCtx = document.getElementById('timeChart').getContext('2d');
            createChart(timeCtx, 'bar', timeData, 'Время выполнения (мс)');
            
            // График ошибок
            const errorCtx = document.getElementById('errorChart').getContext('2d');
            createChart(errorCtx, 'bar', errorData, 'Погрешность');
        </script>
    </div>
</body>
</html>)";
    
    cout << "HTML отчет сохранен в файле report.html" << endl;
}

string ReportGenerator::generateChartData() {
    stringstream ss;
    
    ss << "const methods = [";
    for (size_t i = 0; i < methodNames.size(); i++) {
        ss << "'" << methodNames[i] << "'";
        if (i < methodNames.size() - 1) ss << ", ";
    }
    ss << "];\n\n";
    
    // Данные для итераций
    ss << "const iterationsData = {\n";
    ss << "    labels: methods,\n";
    ss << "    datasets: [{\n";
    ss << "        label: 'Количество итераций',\n";
    ss << "        data: [";
    for (size_t i = 0; i < results.size(); i++) {
        ss << results[i].iterations;
        if (i < results.size() - 1) ss << ", ";
    }
    ss << "],\n";
    ss << "        backgroundColor: ['#3498db', '#2ecc71', '#e74c3c']\n";
    ss << "    }]\n";
    ss << "};\n\n";
    
    // Данные для невязок
    ss << "const residualsData = {\n";
    ss << "    labels: methods,\n";
    ss << "    datasets: [{\n";
    ss << "        label: 'Невязка',\n";
    ss << "        data: [";
    for (size_t i = 0; i < results.size(); i++) {
        ss << scientific << results[i].residual;
        if (i < results.size() - 1) ss << ", ";
    }
    ss << "],\n";
    ss << "        backgroundColor: ['#3498db', '#2ecc71', '#e74c3c']\n";
    ss << "    }]\n";
    ss << "};\n\n";
    
    // Данные для времени
    ss << "const timeData = {\n";
    ss << "    labels: methods,\n";
    ss << "    datasets: [{\n";
    ss << "        label: 'Время (мс)',\n";
    ss << "        data: [";
    for (size_t i = 0; i < results.size(); i++) {
        ss << fixed << setprecision(3) << results[i].computationTime;
        if (i < results.size() - 1) ss << ", ";
    }
    ss << "],\n";
    ss << "        backgroundColor: ['#3498db', '#2ecc71', '#e74c3c']\n";
    ss << "    }]\n";
    ss << "};\n\n";
    
    // Данные для ошибок
    ss << "const errorData = {\n";
    ss << "    labels: methods,\n";
    ss << "    datasets: [{\n";
    ss << "        label: 'Погрешность',\n";
    ss << "        data: [";
    for (size_t i = 0; i < results.size(); i++) {
        ss << scientific << results[i].error;
        if (i < results.size() - 1) ss << ", ";
    }
    ss << "],\n";
    ss << "        backgroundColor: ['#3498db', '#2ecc71', '#e74c3c']\n";
    ss << "    }]\n";
    ss << "};\n";
    
    return ss.str();
}

string ReportGenerator::generateComparisonTable() {
    stringstream ss;
    
    ss << R"(<table>
        <tr>
            <th>Метод</th>
            <th>Итерации</th>
            <th>Невязка</th>
            <th>Погрешность</th>
            <th>Время (мс)</th>
            <th>Оценка сложности</th>
        </tr>)";
    
    for (size_t i = 0; i < results.size(); i++) {
        string complexity;
        if (methodNames[i] == "Метод Гаусса") {
            complexity = "O(n³) - прямая сложность";
        } else {
            complexity = "O(n²) на итерацию - итерационная";
        }
        
        ss << "<tr" << (results[i].residual < 1e-6 ? " class='best'" : "") << ">";
        ss << "<td>" << methodNames[i] << "</td>";
        ss << "<td>" << results[i].iterations << "</td>";
        ss << "<td>" << scientific << results[i].residual << "</td>";
        ss << "<td>" << scientific << results[i].error << "</td>";
        ss << "<td>" << fixed << setprecision(3) << results[i].computationTime << "</td>";
        ss << "<td>" << complexity << "</td>";
        ss << "</tr>";
    }
    
    ss << "</table>";
    return ss.str();
}

string ReportGenerator::generateSolutionTable() {
    stringstream ss;
    
    ss << R"(<table>
        <tr>
            <th>Переменная</th>
            <th>Точное решение</th>)";
    
    for (const auto& method : methodNames) {
        ss << "<th>" << method << "</th>";
    }
    ss << "</tr>";
    
    for (size_t i = 0; i < exactSolution.size(); i++) {
        ss << "<tr>";
        ss << "<td>x<sub>" << i+1 << "</sub></td>";
        ss << "<td>" << fixed << setprecision(6) << exactSolution[i] << "</td>";
        
        for (size_t j = 0; j < results.size(); j++) {
            double diff = fabs(results[j].solution[i] - exactSolution[i]);
            string cls = diff < 1e-6 ? "class='best'" : (diff < 1e-3 ? "" : "class='warning'");
            ss << "<td " << cls << ">" << fixed << setprecision(6) << results[j].solution[i] << "</td>";
        }
        ss << "</tr>";
    }
    
    ss << "</table>";
    return ss.str();
}

void ReportGenerator::generateCSVReport() {
    ofstream csv("results.csv");
    
    csv << "Method,Iterations,Residual,Error,Time(ms)" << endl;
    for (size_t i = 0; i < results.size(); i++) {
        csv << methodNames[i] << ","
            << results[i].iterations << ","
            << scientific << results[i].residual << ","
            << results[i].error << ","
            << fixed << setprecision(3) << results[i].computationTime << endl;
    }
    
    cout << "CSV отчет сохранен в файле results.csv" << endl;
}

void ReportGenerator::printConsoleReport() {
    cout << "\n=== ОТЧЕТ ПО РЕШЕНИЮ СЛАУ ===" << endl;
    cout << "\nСравнение методов:" << endl;
    cout << "------------------------------------------------------------" << endl;
    printf("%-20s %-12s %-12s %-12s %-10s\n", 
           "Метод", "Итерации", "Невязка", "Погрешность", "Время(мс)");
    cout << "------------------------------------------------------------" << endl;
    
    for (size_t i = 0; i < results.size(); i++) {
        printf("%-20s %-12d %-12.2e %-12.2e %-10.3f\n",
               methodNames[i].c_str(),
               results[i].iterations,
               results[i].residual,
               results[i].error,
               results[i].computationTime);
    }
    cout << "------------------------------------------------------------" << endl;
}