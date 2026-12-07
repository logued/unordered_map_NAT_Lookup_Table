#include <iostream>
#include <iostream>
#include <unordered_map>
#include <string>
#include <cstdint>

// Example NAT entry
struct NATEntry {
    std::string internalIP; // e.g., "192.168.1.10"
    uint16_t internalPort;
    std::string externalIP; // e.g., "203.0.113.5"
    uint16_t externalPort;
};

// NAT table: key = (internalIP ":" internalPort), value = NATEntry
static std::unordered_map<std::string, NATEntry> natTable;

// Insert a NAT mapping
void addNATMapping(const std::string& internalIP, uint16_t internalPort,
                   const std::string& externalIP, uint16_t externalPort) {
    std::string key = internalIP + ":" + std::to_string(internalPort);
    natTable[key] = { internalIP, internalPort, externalIP, externalPort };
}

// Lookup a NAT mapping by internal IP and port
bool lookupNAT(const std::string& internalIP, uint16_t internalPort,
               std::string& externalIP, uint16_t& externalPort) {
    std::string key = internalIP + ":" + std::to_string(internalPort);
    auto it = natTable.find(key);
    if (it != natTable.end()) {
        externalIP = it->second.externalIP;
        externalPort = it->second.externalPort;
        return true;
    }
    return false;
}

int main() {
    // Add some NAT entries
    addNATMapping("192.168.1.10", 5000, "203.0.113.5", 8080);
    addNATMapping("192.168.1.20", 4444, "198.51.100.7", 443);

    // Perform a lookup
    std::string extIP;
    uint16_t extPort;
    if (lookupNAT("192.168.1.10", 5000, extIP, extPort)) {
        std::cout << "Mapped to: " << extIP << ":" << extPort << std::endl;
    } else {
        std::cout << "No NAT entry found for 192.168.1.10:5000" << std::endl;
    }

    // Example with non-existent key
    if (lookupNAT("192.168.1.99", 1234, extIP, extPort)) {
        std::cout << "Mapped to: " << extIP << ":" << extPort << std::endl;
    } else {
        std::cout << "No NAT entry found for 192.168.1.99:1234" << std::endl;
    }

    return 0;
}
