/*
  Copyright 2021-2022 David A. Verbree (david@verbree.org)
  
  Permission is hereby granted, free of charge, to any person obtaining a copy 
  of this software and associated documentation files (the "Software"), to deal 
  in the Software without restriction, including without limitation the rights 
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell 
  copies of the Software, and to permit persons to whom the Software is 
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in all 
  copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR 
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, 
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE 
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER 
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, 
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE 
  SOFTWARE.
*/

#include "common.h"
#include <time.h>

#include <string>
#include <algorithm>
using namespace std;

uint64_t getTimeUS()
{
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  uint64_t timeInUS = 
    (uint64_t)ts.tv_sec * 1000000ull + 
    ((uint64_t)ts.tv_nsec/1000ull);
  return timeInUS;
}


bool stringToBool(std::string const& s) {
    // Convert to lowercase for case-insensitive comparison
    std::string lower_s = s;
    std::transform(lower_s.begin(), lower_s.end(), lower_s.begin(), ::tolower);

    if (lower_s == "true" || lower_s == "1") {
        return true;
    } else if (lower_s == "false" || lower_s == "0") {
        return false;
    }
    // Handle invalid input (throw exception, return default, etc.)
    // For this example, we return false for any other input.
    return false;
}
