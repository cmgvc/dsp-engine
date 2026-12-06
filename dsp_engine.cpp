/*
    Encode ASCII text or a small black-and-white icon into bits
    Map them to QPSK (start simple with 2 bits/symbol) and 16-QAM (4 bits/symbol)
    Load them onto FFT frequency bins, and run an IFFT
    bonus: Write your own iterative Cooley-Tukey FFT/IFFT from scratch in C++ (using std::complex) and benchmark its latency against standard libraries.
 */
#include <iostream>
#include <string>
#include <bitset>
#include <vector>

std::bitset<8> AsciiToBinary(char ascii)
{
    unsigned char asciiValue = static_cast<unsigned char>(ascii);
    return std::bitset<8>(asciiValue);
}

std::vector<std::bitset<8>> InputToBinary(const std::string &input)
{
    std::vector<std::bitset<8>> binary;
    for (char character : input)
    {
        binary.push_back(AsciiToBinary(character));
    }
    return binary;
}

std::vector<std::bitset<2>> GroupBitsToQPSK(std::vector<std::bitset<8>> binary)
{
    std::vector<std::bitset<2>> qpskGroups;
    for (const auto &bitset : binary)
    {
        unsigned long val = bitset.to_ulong();
        for (int shift = 6; shift >= 0; shift -= 2)
        {
            qpskGroups.emplace_back((val >> shift) & 0b11);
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
    std::vector<std::bitset<8>> binary = InputToBinary(input);
    for (const auto &bit : binary)
    {
        std::cout << bit << std::endl;
    }

    std::vector<std::bitset<2>> qpskGroups = GroupBitsToQPSK(binary);
    return 0;
}