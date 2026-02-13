#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int maxStudents(vector<vector<char>>& seats) {
        
        int m = seats.size();
        int n = seats[0].size();
        
        vector<int> sum_student_count(1 << n, -1);
        sum_student_count[0] = 0;
        
        for (int row = 0; row < m; ++row) {
            vector<int> next_sum_student_count(1 << n, -1);
            
            int available_seats = 0;
            for (int j = 0; j < n; ++j) {
                if (seats[row][j] == '.') {
                    available_seats |= (1 << j);
                }
            }

            for (int curr_mask = 0; curr_mask < (1 << n); ++curr_mask) {

                if ((curr_mask & available_seats) != curr_mask) continue;
                if (curr_mask & (curr_mask >> 1)) continue;

                int student_count = __builtin_popcount(curr_mask);

                for (int prev_mask = 0; prev_mask < (1 << n); ++prev_mask) {

                    if (sum_student_count[prev_mask] == -1) continue;
                    if (curr_mask & (prev_mask >> 1)) continue;
                    if (curr_mask & (prev_mask << 1)) continue;

                    next_sum_student_count[curr_mask] = max(next_sum_student_count[curr_mask], sum_student_count[prev_mask] + student_count);
                }
            }
            sum_student_count = next_sum_student_count;
        }

        return *max_element(sum_student_count.begin(), sum_student_count.end());
    }

};
