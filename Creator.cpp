#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>


#pragma pack(push, 1)
struct employee {
    int num;
    char name[10];
    double hours;
};
#pragma pack(pop)

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: Creator <binary_file_name> <record_count>" << std::endl;
        return 1;
    }

    const char* filename = argv[1];
    int count = std::atoi(argv[2]);
    if (count <= 0) {
        std::cerr << "Record count must be positive." << std::endl;
        return 1;
    }

    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) {
        std::cerr << "Cannot create file: " << filename << std::endl;
        return 1;
    }

    for (int i = 0; i < count; ++i) {
        employee emp;
        std::cout << "Enter employee #" << (i + 1) << ":\n";
        std::cout << "  ID (int): ";
        std::cin >> emp.num;
        std::cout << "  Name (max 9 chars): ";
        std::cin >> emp.name;
        emp.name[9] = '\0';
        std::cout << "  Hours worked: ";
        std::cin >> emp.hours;

        outFile.write(reinterpret_cast<char*>(&emp), sizeof(emp));
        if (!outFile) {
            std::cerr << "Error writing to file." << std::endl;
            return 1;
        }
    }

    outFile.close();
    std::cout << "Binary file '" << filename << "' created with " << count << " records." << std::endl;
    return 0;
}