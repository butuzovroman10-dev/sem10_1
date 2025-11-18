#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include "LinearSystemSolver.h"
#include <vector>
#include <string>
#include <fstream>

class ReportGenerator {
private:
    std::vector<std::string> methodNames;
    std::vector<MethodResult> results;
    std::vector<double> exactSolution;
    std::vector<std::vector<double>> matrix;
    std::vector<double> vectorB;
    
public:
    ReportGenerator(const std::vector<std::string>& methods,
                   const std::vector<MethodResult>& res,
                   const std::vector<double>& exact,
                   const std::vector<std::vector<double>>& A,
                   const std::vector<double>& b);
    
    void generateHTMLReport();
    void generateCSVReport();
    void printConsoleReport();
    
private:
    std::string generateChartData();
    std::string generateSolutionTable();
    std::string generateComparisonTable();
};

#endif