class Solution {
    public boolean isAnagram(String s, String t) {
        int[] indexes1 = new int[26];
        int[] indexes2 = new int[26];
        if(s.length() != t.length()){
            return false;
        }
        for(int i=0;i<s.length();i++){
            indexes1[s.charAt(i) - 97] += 1;
            indexes2[t.charAt(i) - 97] += 1;
        }

        for(int i=0;i<26;i++){
            if(indexes1[i] != indexes2[i]){
                return false;
            }
        }
        return true;
    }
}