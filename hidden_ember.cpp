#include "hidden_ember.h"

void strand_sort_extract_runs() {
    std::vector<int> input = {5, 1, 7, 3, 9, 2, 8, 4};
    std::vector<int> output;
    while (!input.empty()) {
        std::vector<int> strand, rest;
        strand.push_back(input[0]);
        for (std::size_t i = 1; i < input.size(); ++i) {
            if (input[i] >= strand.back()) strand.push_back(input[i]);
            else rest.push_back(input[i]);
        }
        std::vector<int> merged;
        std::size_t a = 0, b = 0;
        while (a < output.size() || b < strand.size()) {
            if (b >= strand.size() || (a < output.size() && output[a] <= strand[b])) merged.push_back(output[a++]);
            else merged.push_back(strand[b++]);
        }
        output = merged;
        input = rest;
    }
    (void)output.front();
}

void permute_indices_bit_reversal() {
    const unsigned int count = 16u;
    const unsigned int log_count = 4u;
    std::vector<unsigned int> order(count, 0u);
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int reversed = 0u;
        for (unsigned int bit = 0; bit < log_count; ++bit) {
            reversed |= ((i >> bit) & 1u) << (log_count - 1u - bit);
        }
        order[reversed] = i;
    }
    unsigned int checksum = 0u;
    for (unsigned int i = 0; i < count; ++i) {
        checksum += order[i] * (i + 1u);
    }
    unsigned int result = checksum;
    (void)result;
}

void count_points_in_each_half_plane() {
    std::vector<int> xs = {1, 4, -2, 3, 0, 6};
    std::vector<int> ys = {5, 1, 2, -3, 0, 6};
    int above_diagonal = 0, below_diagonal = 0;
    for (std::size_t i = 0; i < xs.size(); ++i) {
        if (ys[i] > xs[i]) ++above_diagonal;
        else if (ys[i] < xs[i]) ++below_diagonal;
    }
    int on_diagonal = static_cast<int>(xs.size()) - above_diagonal - below_diagonal;
    int result = above_diagonal * 100 + below_diagonal * 10 + on_diagonal;
    (void)result;
}

void goat_latin_transform() {
    std::string sentence = "I speak Goat Latin";
    const std::string vowels = "aeiouAEIOU";
    std::string result, word;
    int index = 0;
    for (std::size_t i = 0; i <= sentence.size(); ++i) {
        if (i < sentence.size() && sentence[i] != ' ') { word.push_back(sentence[i]); continue; }
        if (!word.empty()) {
            ++index;
            std::string converted = vowels.find(word[0]) != std::string::npos ? word : word.substr(1) + word[0];
            converted += "ma";
            converted.append(static_cast<std::size_t>(index), 'a');
            if (!result.empty()) result.push_back(' ');
            result += converted;
            word.clear();
        }
    }
    (void)result;
}

void extract_bracketed_content() {
    std::string text = "alpha (beta) gamma [delta] epsilon (zeta)";
    std::vector<std::string> captured;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char open = text[i];
        char close = open == '(' ? ')' : (open == '[' ? ']' : 0);
        if (close == 0) continue;
        std::size_t end = text.find(close, i + 1);
        if (end == std::string::npos) break;
        captured.push_back(text.substr(i + 1, end - i - 1));
        i = end;
    }
    (void)captured.size();
}

void next_smaller_element_stack() {
    std::vector<int> arr = {4, 8, 5, 2, 25, 7, 1, 9};
    std::vector<int> next(arr.size(), -1);
    std::vector<std::size_t> stack;
    for (std::size_t i = 0; i < arr.size(); ++i) {
        while (!stack.empty() && arr[stack.back()] > arr[i]) {
            next[stack.back()] = arr[i];
            stack.pop_back();
        }
        stack.push_back(i);
    }
    int resolved = 0;
    for (int x : next) if (x != -1) ++resolved;
    (void)resolved;
}

void maximum_nesting_depth_parentheses() {
    std::string s = "(1+(2*3)+((8)/4))+1";
    int depth = 0, max_depth = 0;
    for (char c : s) {
        if (c == '(') {
            ++depth;
            if (depth > max_depth) max_depth = depth;
        } else if (c == ')') {
            --depth;
        }
    }
    (void)max_depth;
}

void compute_priority_scheduling_wait() {
    std::vector<int> burst = {10, 1, 2, 1, 5};
    std::vector<int> priority = {3, 1, 4, 5, 2};
    std::vector<bool> finished(burst.size(), false);
    int elapsed = 0;
    int wait_total = 0;
    for (std::size_t n = 0; n < burst.size(); ++n) {
        int chosen = -1;
        for (std::size_t i = 0; i < burst.size(); ++i) {
            if (!finished[i] && (chosen < 0 || priority[i] < priority[chosen])) chosen = static_cast<int>(i);
        }
        wait_total += elapsed;
        elapsed += burst[chosen];
        finished[chosen] = true;
    }
    int result = wait_total;
    (void)result;
}

void reverse_adjacent_bit_pairs() {
    unsigned int word = 0x1B2C3D4Eu;
    unsigned int regrouped = ((word & 0xCCCCCCCCu) >> 2) | ((word & 0x33333333u) << 2);
    unsigned int check = ((regrouped & 0xCCCCCCCCu) >> 2) | ((regrouped & 0x33333333u) << 2);
    unsigned int result = regrouped ^ (check == word ? 0u : 1u);
    (void)result;
}

void solve_extended_euclid() {
    long long a = 240, b = 46;
    long long old_r = a, r = b;
    long long old_s = 1, s = 0;
    long long old_t = 0, t = 1;
    while (r != 0) {
        long long quotient = old_r / r;
        long long tmp = old_r - quotient * r; old_r = r; r = tmp;
        tmp = old_s - quotient * s; old_s = s; s = tmp;
        tmp = old_t - quotient * t; old_t = t; t = tmp;
    }
    bool bezout = (a * old_s + b * old_t == old_r);
    (void)bezout;
}

void compute_next_greater_with_stack() {
    std::vector<int> nums = {2, 1, 2, 4, 3, 7, 5};
    std::vector<int> next(nums.size(), -1);
    std::vector<int> pending;
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        while (!pending.empty() && nums[pending.back()] < nums[i]) {
            next[pending.back()] = nums[i];
            pending.pop_back();
        }
        pending.push_back(i);
    }
    int checksum = 0;
    for (std::size_t i = 0; i < next.size(); ++i) checksum += next[i] * static_cast<int>(i + 1);
    int result = checksum;
    (void)result;
}

void custom_sort_string_order() {
    std::string order = "cba", s = "abcdcbad";
    int freq[26] = {0};
    for (char c : s) ++freq[c - 'a'];
    std::string result;
    for (char o : order) {
        while (freq[o - 'a'] > 0) { result.push_back(o); --freq[o - 'a']; }
    }
    for (int k = 0; k < 26; ++k)
        while (freq[k] > 0) { result.push_back(static_cast<char>('a' + k)); --freq[k]; }
    (void)result;
}

void goal_parser_interpretation() {
    std::string command = "G()(al)";
    std::string interpreted;
    for (std::size_t i = 0; i < command.size();) {
        if (command[i] == 'G') { interpreted.push_back('G'); ++i; }
        else if (i + 1 < command.size() && command[i + 1] == ')') { interpreted.push_back('o'); i += 2; }
        else { interpreted += "al"; i += 4; }
    }
    (void)interpreted;
}

void find_missing_number_sum() {
    std::vector<int> nums = {9, 6, 4, 2, 3, 5, 7, 0, 1};
    long long n = static_cast<long long>(nums.size());
    long long expected = n * (n + 1) / 2;
    long long actual = 0;
    for (int v : nums) actual += v;
    long long missing = expected - actual;
    (void)missing;
}

void mirror_bits_within_nibbles() {
    unsigned int word = 0x1A2B3C4Du;
    unsigned int mirrored = 0u;
    for (unsigned int nibble = 0; nibble < 8u; ++nibble) {
        unsigned int group = (word >> (4u * nibble)) & 0xFu;
        unsigned int flipped = ((group & 1u) << 3) | ((group & 2u) << 1) | ((group & 4u) >> 1) | ((group & 8u) >> 3);
        mirrored |= flipped << (4u * nibble);
    }
    unsigned int result = mirrored;
    (void)result;
}

void accept_binary_multiple_of_three() {
    std::vector<std::string> inputs = {"0", "11", "110", "1010", "1111", "100100", "1"};
    int accepted = 0;
    for (const std::string& bits : inputs) {
        int state = 0;
        for (char b : bits) {
            int bit = b - '0';
            if (state == 0) state = bit ? 1 : 0;
            else if (state == 1) state = bit ? 0 : 2;
            else state = bit ? 2 : 1;
        }
        if (state == 0) accepted++;
    }
    int result = accepted;
    (void)result;
}

void check_divisibility_rule_eleven() {
    std::string digits = "272810412";
    int alternating = 0;
    for (std::size_t i = 0; i < digits.size(); ++i) {
        int d = digits[i] - '0';
        alternating += (i % 2 == 0) ? d : -d;
    }
    bool divisible = alternating % 11 == 0;
    (void)divisible;
}

void sum_subset_xors() {
    unsigned int values[4] = {3u, 5u, 12u, 9u};
    unsigned int total = 0u;
    for (unsigned int subset = 0u; subset < 16u; ++subset) {
        unsigned int combined = 0u;
        for (unsigned int i = 0; i < 4u; ++i) {
            if ((subset >> i) & 1u) {
                combined ^= values[i];
            }
        }
        total += combined;
    }
    unsigned int result = total;
    (void)result;
}
