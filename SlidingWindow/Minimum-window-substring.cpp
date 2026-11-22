class Solution {
public:
    string minWindow(string s, string t) {
        
        unordered_map<char,int> mp;
        for(auto ele : t)
        {
            mp[ele]++;
        }

        int left = 0, right=0;
        int count = 0;
        int needed = t.size();
        int mLen = INT_MAX;
        int start = -1;

        for( right = 0 ; right < s.size(); right++)
        {
            if(mp.count(s[right])){
                if(mp[s[right]] > 0)
                {
                    count++;
                }
                mp[s[right]]--;
            }

            while(count == needed) {

                if (mLen > right - left + 1)
                {
                    mLen = right - left + 1;
                    start = left;
                }

                if(mp.count(s[left]))
                {
                    mp[s[left]]++;
                    if(mp[s[left]] > 0)
                    {
                        count--;
                    }
                }
                left++;
            }
        }

        return (mLen != INT_MAX) ? s.substr(start,mLen) : "";
    }
};
