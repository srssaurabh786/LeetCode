class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {

        vector<int> ans;

        if (words.empty() || s.empty())
            return ans;

        int wordLen = words[0].size();
        int wordCount = words.size();
        int totalLen = wordLen * wordCount;

        if (s.size() < totalLen)
            return ans;

        unordered_map<string, int> mp;

        for (string word : words) {
            mp[word]++;
        }

        for (int i = 0; i < wordLen; i++) {

            int left = i;
            int count = 0;

            unordered_map<string, int> seen;

            for (int j = i; j + wordLen <= s.size(); j += wordLen) {

                string word = s.substr(j, wordLen);

                if (mp.find(word) == mp.end()) {
                    seen.clear();
                    count = 0;
                    left = j + wordLen;
                    continue;
                }

                seen[word]++;
                count++;

                while (seen[word] > mp[word]) {

                    string leftWord = s.substr(left, wordLen);

                    seen[leftWord]--;
                    count--;
                    left += wordLen;
                }

                if (count == wordCount) {

                    ans.push_back(left);

                    string leftWord = s.substr(left, wordLen);

                    seen[leftWord]--;
                    count--;
                    left += wordLen;
                }
            }
        }

        return ans;
    }
};