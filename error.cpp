#include "error.h"
#include <iostream>

void inject_error(BitVec &v)
{
    int choice;
    std::cout << "\nERROR INJECTION MENU\n";
    std::cout << "1. Single bit\n";
    std::cout << "2. Two isolated bits\n";
    std::cout << "3. Odd number of bits\n";
    std::cout << "4. Burst error (any length)\n";
    std::cout << "5. Hamming distance >= 1 (manual positions)\n";
    std::cout << "0. No error\n";
    std::cout << "Choice: ";
    std::cin >> choice;

    std::vector<int> positions;

    switch (choice)
    {
    case 0:
        std::cout << "No error injected.\n";
        return;

    case 1:
        std::cout << "Enter bit position (0-" << v.size() - 1 << "): ";
        int pos1;
        std::cin >> pos1;
        positions.push_back(pos1);
        break;

    case 2:
        std::cout << "Enter two bit positions separated by space: ";
        int p1, p2;
        std::cin >> p1 >> p2;
        positions.push_back(p1);
        positions.push_back(p2);
        break;

    case 3:
        std::cout << "Enter odd number of positions (space separated, end with -1): ";
        while (true)
        {
            int p;
            std::cin >> p;
            if (p == -1)
                break;
            positions.push_back(p);
        }
        if (positions.size() % 2 == 0)
            positions.push_back(positions.back() + 1); // ensure odd
        break;

    case 4:
        std::cout << "Enter starting position and length: ";
        int start, length;
        std::cin >> start >> length;
        for (int i = 0; i < length; ++i)
            positions.push_back(start + i);
        break;

    case 5:
        std::cout << "Enter positions manually (space separated, end with -1): ";
        while (true)
        {
            int p;
            std::cin >> p;
            if (p == -1)
                break;
            positions.push_back(p);
        }
        break;

    default:
        std::cout << "Invalid choice.\n";
        return;
    }

        for (auto p : positions)
    {
        if (p >= 0 && p < (int)v.size())
            v[p] = v[p] ^ 1;
    }

    std::cout << "Error injected at positions: ";
    for (auto p : positions)
        std::cout << p << " ";
    std::cout << std::endl;
}
