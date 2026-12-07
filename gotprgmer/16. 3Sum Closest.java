class Solution {
    public int threeSumClosest(int[] nums, int target) {
        int val = Integer.MAX_VALUE;
        int ans = -1;
        for(int i=0;i<nums.length-2 ; i++){
            for(int j=i+1;j<nums.length-1;j++){
                for(int k=j+1;k<nums.length;k++){
                    int curNum = nums[i] + nums[j] + nums[k];
                    if(Math.abs(target-curNum) < val){
                        val = Math.abs(target-curNum);
                        ans = curNum;
                    }
                }
            }
        }
        return ans;
    }
}