
class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> ans;
        vector<string> parts;

        backtrack(s, 0, parts, ans);
        return ans;
    }

    void backtrack(string &s, int index,
                   vector<string> &parts,
                   vector<string> &ans) {

        if (parts.size() == 4) {
            if (index == s.size()) {
                ans.push_back(
                    parts[0] + "." + parts[1] + "." +
                    parts[2] + "." + parts[3]
                );
            }
            return;
        }

        for (int len = 1; len <= 3; len++) {
            if (index + len > s.size()) break;

            string segment = s.substr(index, len);

            if (segment.size() > 1 && segment[0] == '0')
                continue;

            int num = stoi(segment);

            if (num > 255) continue;

            parts.push_back(segment);

            backtrack(s, index + len, parts, ans);

            parts.pop_back();
        }
    }
};
