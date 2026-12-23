class Solution {
    private int ansLeft;
    private int ansRight;
    public String longestPalindrome(String s) {
        // 홀수에서 짝수로 넘어가면
        // babad
        // b, ba, bab, baba, babad
        // a, aba
        // 홀수 팰린드롬 카운트
        ansLeft = 0;
        ansRight = 0;
        for(int i=0;i<s.length();i++){
            palindrome(i, i, s);
        }

        // 짝수 팰린드롬 카운트
        for(int i=0;i<s.length()-1;i++){
            palindrome(i, i+1, s);
        }
        return s.substring(ansLeft, ansRight + 1);

    }
    private void palindrome(int l, int r, String s){
        // left와 right를 비교함
        // 마지막에 ans보다 큰지 확인하고
        // 클 경우에만 ans, ansLeft, ansRight를 갱신

            int left = l;
            int right = r;
            while(left >= 0 && right <= s.length()-1 && s.charAt(left) == s.charAt(right)){
                    left -= 1;
                    right += 1;
            }
            left ++;
            right --;
            if(right - left > ansRight - ansLeft){
                ansLeft = left;
                ansRight = right;
            }
    }
}