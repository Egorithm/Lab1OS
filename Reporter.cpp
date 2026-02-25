#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <algorithm>

#pragma pack(push, 1)
struct employee {
    int num;
    char name[10];
    double hours;
};
#pragma pack(pop)

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: Reporter <binary_file> <report_file> <hourly_rate>" << std::endl;
        return 1;
    }

    const char* binFile = argv[1];
    const char* repFile = argv[2];
    double rate = std::atof(argv[3]);
    if (rate <= 0) {
        std::cerr << "Hourly rate must be positive." << std::endl;
        return 1;
    }

    std::ifstream inFile(binFile, std::ios::binary);
    if (!inFile) {
        std::cerr << "Cannot open binary file: " << binFile << std::endl;
        return 1;
    }

    std::vector<employee> employees;
    employee emp;
    while (inFile.read(reinterpret_cast<char*>(&emp), sizeof(emp))) {
        employees.push_back(emp);
    }
    inFile.close();

    std::sort(employees.begin(), employees.end(),
              [](const employee& a, const employee& b) { return a.num < b.num; });

    std::ofstream outFile(repFile);
    if (!outFile) {
        std::cerr << "Cannot create report file: " << repFile << std::endl;
        return 1;
    }

    outFile << "Report for file \"" << binFile << "\"\n";
    outFile << "Employee ID, Name, Hours, Salary\n";

    for (const auto& e : employees) {
        double salary = e.hours * rate;
        outFile << e.num << ", "
                << e.name << ", "
                << std::fixed << std::setprecision(2) << e.hours << ", "
                << salary << "\n";
    }

    outFile.close();
    std::cout << "Report created: " << repFile << std::endl;
    return 0;
}