#include <iostream>
#include <vector>

void keep_valid(const std::vector<float> &ranges, float lo, float hi, std::vector<float> &out_ranges) {
    for( const float range : ranges) {
        if(range >= lo && range <= hi) {
            out_ranges.push_back(range);
        }
    }
}

void check(const char* name, const std::vector<float> &got, const std::vector<float> &expected, std::size_t &failures) {
    if(got != expected) {
        std::cout << "FAIL " << name << ": got ";
        for(std::size_t i = 0; i < got.size(); ++i) {
            std::cout << got[i] << " ";
        }
        std::cout << "expected ";
        for(std::size_t i = 0; i < expected.size(); ++i) {
            std::cout << expected[i] << " ";
        }
        std::cout << "\n";
        failures++;
        return;
    }
    std::cout << "ok " << name << "\n";
}

int main() {
    struct TestCase {
        const char *label;
        std::vector<float> ranges;
        float lo;
        float hi;
        std::vector<float> want;
    };

    const TestCase tests[] = {
        {"empty",       {},                         0.5f, 5.0f, {}},
        {"all_valid",   {1.0f, 2.0f, 3.0f},         0.5f, 5.0f, {1.0f, 2.0f, 3.0f}},
        {"none_valid",  {0.25f, 9.0f},              0.5f, 5.0f, {}},
        {"mixed_order", {0.25f, 1.5f, 7.0f, 2.5f},  0.5f, 5.0f, {1.5f, 2.5f}},
        {"on_bounds",   {0.5f, 5.0f},               0.5f, 5.0f, {0.5f, 5.0f}},
        {"last_valid",  {9.0f, 3.0f},               0.5f, 5.0f, {3.0f}},
    };

    const std::size_t total = std::size(tests);
    std::size_t failures = 0;

    for(const TestCase &tc : tests) {
        std::vector<float> got;
        keep_valid(tc.ranges, tc.lo, tc.hi, got);
        check(tc.label, got, tc.want, failures);
    }

    std::cout << total - failures << "/" << total << " passed\n";
    return failures != 0;
}
