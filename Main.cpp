#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
#include <iomanip>

#pragma pack(push, 1)
struct employee {
    int num;
    char name[10];
    double hours;
};
#pragma pack(pop)

bool runProcessAndWait(const std::string& cmdLine) {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    char* cmd = new char[cmdLine.size() + 1];
    strcpy(cmd, cmdLine.c_str());
    if (!CreateProcess(NULL, cmd, nullptr, nullptr, FALSE, 0,
                       nullptr, nullptr, &si, &pi)) {
        std::cerr << "CreateProcess failed. Command: " << cmdLine
                  << " Error: " << GetLastError() << std::endl;
        delete[] cmd;
        return false;
    }
    delete[] cmd;
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return true;
}
void showBinaryFile(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Cannot open binary file: " << filename << std::endl;
        return;
    }

    std::cout << "\n--- Contents of binary file '" << filename << "' ---\n";
    employee emp;
    int recNo = 1;
    while (inFile.read(reinterpret_cast<char*>(&emp), sizeof(emp))) {
        std::cout << "Record " << recNo++ << ": ID=" << emp.num
                  << ", Name=" << emp.name
                  << ", Hours=" << std::fixed << std::setprecision(2) << emp.hours << std::endl;
    }
    inFile.close();
    std::cout << "----------------------------------------\n\n";
}

void showReportFile(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cerr << "Cannot open report file: " << filename << std::endl;
        return;
    }

    std::cout << "\n--- Report file '" << filename << "' ---\n";
    std::string line;
    while (std::getline(inFile, line)) {
        std::cout << line << std::endl;
    }
    inFile.close();
    std::cout << "----------------------------------------\n";
}

int main() {
    std::string binFileName;
    int recordCount;
    std::cout << "Enter binary file name: ";
    std::cin >> binFileName;
    std::cout << "Enter number of records: ";
    std::cin >> recordCount;

std::string creatorCmd = "Creator.exe \"" + binFileName + "\" " + std::to_string(recordCount);
std::cout << "Launching Creator..." << std::endl;
    if (!runProcessAndWait(creatorCmd)) {
        std::cerr << "Failed to run Creator." << std::endl;
        return 1;
    }

    showBinaryFile(binFileName);

    std::string reportFileName;
    double hourlyRate;
    std::cout << "Enter report file name: ";
    std::cin >> reportFileName;
    std::cout << "Enter hourly payment rate: ";
    std::cin >> hourlyRate;
    
std::string reporterCmd = "Reporter.exe \"" + binFileName + "\" \"" + reportFileName + "\" " + std::to_string(hourlyRate);
std::cout << "Launching Reporter..." << std::endl;
    if (!runProcessAndWait(reporterCmd)) {
        std::cerr << "Failed to run Reporter." << std::endl;
        return 1;
    }

    showReportFile(reportFileName);

    std::cout << "Done." << std::endl;
    return 0;
}