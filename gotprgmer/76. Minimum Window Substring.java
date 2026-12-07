class Solution {
    public String minWindow(String s, String t) {
        int[] target = new int[128];
        int[] window = new int[128];

        int required = 0;
        int formed = 0;

        // 필요한 문자 개수 및 종류 계산
        for (char c : t.toCharArray()) {
            if (target[c] == 0) {
                required++;
            }
            target[c]++;
        }

        int left = 0;
        int ans = Integer.MAX_VALUE;
        int minStart = 0;

        for (int right = 0; right < s.length(); right++) {
            char c = s.charAt(right);
            window[c]++;

            // 필요한 개수를 충족한 순간
            if (window[c] == target[c]) {
                formed++;
            }

            // 모든 문자 종류를 충족하면 윈도우 축소
            while (formed == required) {
                int len = right - left + 1;

                if (len < ans) {
                    ans = len;
                    minStart = left;
                }

                char removed = s.charAt(left);

                // 필요 개수보다 작아지기 직전
                if (window[removed] == target[removed]) {
                    formed--;
                }

                window[removed]--;
                left++;
            }
        }

        return minLen == Integer.MAX_VALUE
                ? ""
                : s.substring(minStart, minStart + ans);
    }
}