#include "constants/common.hpp"
#include "constants/registry.hpp"
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

using namespace std;
using namespace chrono;

int main(int argc, char* argv[]) {
  if ((argc == 2 || argc == 3) && string_view(argv[1]) == "--list") {
    bool found = false;
    for (const auto& entry : constants::methods()) {
      if (argc == 2 || entry.constant == argv[2]) {
        cout << entry.constant << "\t" << entry.name << endl;
        found = true;
      }
    }
    if (!found) {
      cerr << "Unknown constant: " << argv[2] << endl;
      return 1;
    }
    return 0;
  }
  if (argc == 2 && string_view(argv[1]) == "--help") {
    cout << "Usage: constants CONSTANT METHOD DIGITS [OUTPUT_FILE]" << endl;
    cout << "       constants --list [CONSTANT]" << endl;
    cout << "DIGITS counts decimal places; output is truncated." << endl;
    return 0;
  }
  if (argc < 4 || argc > 5) {
    cerr << "Usage: constants CONSTANT METHOD DIGITS [OUTPUT_FILE]" << endl;
    return 1;
  }
  try {
    string_view name = argv[1];
    string_view method = argv[2];
    int64_t digits = constants::parse_digits(argv[3]);
    const constants::method* selected = nullptr;
    for (const auto& entry : constants::methods()) {
      if (entry.constant == name && entry.name == method) {
        selected = &entry;
        break;
      }
    }
    if (selected == nullptr) {
      throw invalid_argument("unknown constant/method: " + string(name) + "/" + string(method));
    }
    auto start = steady_clock::now();
    mpz_class result = selected->compute(digits);
    auto computed = steady_clock::now();
    if (selected->verify != nullptr && !selected->verify(result, digits)) {
      throw runtime_error("verification failed; no result written");
    }
    auto verified = steady_clock::now();
    if (selected->verify == nullptr) {
      cerr << "Warning: no verifier available; result is unverified." << endl;
    }
    string decimal = constants::format_decimal(result, digits);
    auto formatted = steady_clock::now();
    if (argc == 5) {
      ofstream file(argv[4]);
      file << decimal << endl;
      file.close();
      if (!file) {
        throw runtime_error("could not write output file");
      }
    } else {
      cout << decimal << endl;
      if (!cout) {
        throw runtime_error("could not write standard output");
      }
    }
    auto written = steady_clock::now();
    cerr << "Constant: " << name << endl;
    cerr << "Method: " << method << endl;
    cerr << "Decimal places: " << digits << endl;
    cerr << "Verified: " << (selected->verify != nullptr ? "yes" : "no") << endl;
    cerr << "Computation: " << duration<double>(computed - start).count() << " s" << endl;
    cerr << "Verification: " << duration<double>(verified - computed).count() << " s" << endl;
    cerr << "Decimal conversion: " << duration<double>(formatted - verified).count() << " s" << endl;
    cerr << "Output: " << duration<double>(written - formatted).count() << " s" << endl;
  } catch (const exception& error) {
    cerr << "Error: " << error.what() << endl;
    return 1;
  }
}
