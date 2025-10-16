#include <iostream>
#include <vector>
#include <string>
#include <iomanip> 

#include "tlv.h"

int main() {
    std::cout << "--- TLV Encoder Demonstration ---\n\n";
    std::string value = "test";

    auto result = tlvBinaryEncoding(value, TypeFlags::STRING);

    return 0;
}