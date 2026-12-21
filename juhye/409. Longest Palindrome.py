from collections import Counter


class Solution:
    def longestPalindrome(self, s: str) -> int:
        # 홀수 개수 (남는 카드)
        odd = sum(cnt % 2 for cnt in Counter(s).values())

        if odd == 0:
            return len(s)

        return len(s) - odd + 1
