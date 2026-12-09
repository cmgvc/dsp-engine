/*
    CHLOE GAVRILOVIC
    2026-12-08
*/

#include <iostream>
#include <string>
#include <bitset>
#include <vector>
#include "logger.hpp"

std::bitset<8> AsciiToBinary(char ascii)
{
    unsigned char asciiValue = static_cast<unsigned char>(ascii);
    return std::bitset<8>(asciiValue);
}

std::vector<std::bitset<8>> ConvertInputToBinary(const std::string &input)
{
    std::vector<std::bitset<8>> binary;
    for (char character : input)
    {
        binary.push_back(AsciiToBinary(character));
    }
    return binary;
}

std::vector<std::pair<int, int>> MapBitsToQPSK(std::vector<std::bitset<8>> binary)
{
    std::vector<std::bitset<2>> twoBitGroups;
    for (const auto &bitset : binary)
    {
        unsigned long val = bitset.to_ulong();
        for (int shift = 6; shift >= 0; shift -= 2)
        {
            twoBitGroups.emplace_back((val >> shift) & 0b11);
        }
    }
    std::vector<std::pair<int, int>> qpskGroups;
    for (const auto &twoBit : twoBitGroups)
    {
        switch (twoBit.to_ulong())
        {
            case 0b00:
                qpskGroups.push_back(std::pair<int, int>(1, 1));
            case 0b01:
                qpskGroups.push_back(std::pair<int, int>(-1, 1));
            case 0b10:
                qpskGroups.push_back(std::pair<int, int>(1, -1));
            case 0b11:
                qpskGroups.push_back(std::pair<int, int>(-1, -1));
        }
    }

    return qpskGroups;
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        return 0;
    }
    std::string input = argv[1];
    std::vector<std::bitset<8>> binary = ConvertInputToBinary(input);
    for (const auto &bit : binary)
    {
        std::cout << bit << std::endl;
    }
    Logger logger;
    logger.CreateLogger();
    logger.Log(LogLevel::ERROR, "hello");
    std::vector<std::pair<int, int>> qpskGroups = MapBitsToQPSK(binary);
    return 0;
}