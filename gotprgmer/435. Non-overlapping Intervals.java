class Solution {
    public int eraseOverlapIntervals(int[][] intervals) {
        Arrays.sort(intervals, (a, b) -> Integer.compare(a[1], b[1]));
        int st = intervals[0][0];
        int ed = intervals[0][1];
        int exItems = 0;
        for(int i=1;i<intervals.length;i++){
            int curSt = intervals[i][0];
            int curEd = intervals[i][1];
            if(ed <= curSt){
                ed = curEd;
            }
            else{
                exItems ++;
            }
        }
        return exItems;
    }
}