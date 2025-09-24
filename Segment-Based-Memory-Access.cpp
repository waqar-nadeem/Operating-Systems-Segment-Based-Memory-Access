#include <iostream>
#include <unordered_map>

using namespace std;

class SegmentationSystem {
private:
    struct Segment {
        int baseAddress;
        int limit;
    };

    unordered_map<string, Segment> segmentTable;

public:
    SegmentationSystem() {
        segmentTable["Code"] = {0x1000, 10 * 1024};  // Code segment: base 0x1000, limit 10 KB
        segmentTable["Data"] = {0x2000, 8 * 1024};   // Data segment: base 0x2000, limit 8 KB
        segmentTable["Stack"] = {0x3000, 4 * 1024};  // Stack segment: base 0x3000, limit 4 KB
    }

    void accessMemory(string segmentName, int offset) {
        if (segmentTable.find(segmentName) == segmentTable.end()) {
            cout << "Error: Invalid segment name!" << endl;
            return;
        }

        Segment segment = segmentTable[segmentName];

        if (offset < 0 || offset >= segment.limit) {
            cout << "Segment fault: Offset " << offset << " exceeds limit of " << segment.limit << " bytes in " << segmentName << " segment!" << endl;
        } else {
            int physicalAddress = segment.baseAddress + offset;
            cout << "Accessing " << segmentName << " segment with offset " << offset << " KB" << endl;
            cout << "Physical Address: 0x" << hex << physicalAddress << dec << endl;
        }
    }

    void interactiveAccess() {
        string segmentName;
        int offset;

        cout << "Enter segment name (Code, Data, Stack): ";
        cin >> segmentName;
        cout << "Enter offset (in KB): ";
        cin >> offset;

        accessMemory(segmentName, offset);
    }
};

int main() {
    SegmentationSystem segmentationSystem;

    segmentationSystem.accessMemory("Data", 5 * 1024);  // Valid access (within Data segment limit)
    segmentationSystem.accessMemory("Stack", 6 * 1024); // Invalid access (exceeds Stack segment limit)

    segmentationSystem.interactiveAccess();  // User input access simulation

    return 0;
}
