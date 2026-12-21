import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.*;

public class Main {
    static int[] direction;
    static int[][] loc;                 // loc[k] = {r, c}
    static Deque<Integer>[][] mapList;
    static int[] d_r = {0,0,0,-1,1};
    static int[] d_c = {0,1,-1,0,0};
    static int[][] map;
    static int N, K;

    public static void main(String[] args) throws IOException{
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        N = Integer.parseInt(st.nextToken());
        K = Integer.parseInt(st.nextToken());

        map = new int[N+1][N+1];
        for(int i=1;i<=N;i++){
            st = new StringTokenizer(br.readLine());
            for(int j=1;j<=N;j++){
                map[i][j] = Integer.parseInt(st.nextToken());
            }
        }

        direction = new int[K+1];
        loc = new int[K+1][2];
        mapList = new ArrayDeque[N+1][N+1];
        for(int i=1;i<=N;i++)
            for(int j=1;j<=N;j++)
                mapList[i][j] = new ArrayDeque<>();

        for(int k=1;k<=K;k++){
            st = new StringTokenizer(br.readLine());
            int r = Integer.parseInt(st.nextToken());
            int c = Integer.parseInt(st.nextToken());
            int d = Integer.parseInt(st.nextToken());
            direction[k] = d;
            loc[k][0] = r;
            loc[k][1] = c;
            mapList[r][c].add(k);
        }

        for(int i=1;i<=1000;i++){
            if(!turn()){
                System.out.println(i);
                return;
            }
        }
        System.out.println(-1);
    }

    static boolean isBlocked(int r, int c){
        return r < 1 || r > N || c < 1 || c > N || map[r][c] == 2;
    }

    public static boolean turn(){
        for(int k=1;k<=K;k++){
            int curR = loc[k][0];
            int curC = loc[k][1];
            if(mapList[curR][curC].getFirst() != k) continue;

            int curD = direction[k];
            int nxtR = curR + d_r[curD];
            int nxtC = curC + d_c[curD];

            if(isBlocked(nxtR, nxtC)){
                curD = changeDir(curD);
                direction[k] = curD;
                nxtR = curR + d_r[curD];
                nxtC = curC + d_c[curD];
                if(isBlocked(nxtR, nxtC)) continue;
            }

            if(move(map[nxtR][nxtC], curR, curC, nxtR, nxtC) == -1){
                return false;
            }
        }
        return true;
    }

    public static int move(int color, int curR, int curC, int nxtR, int nxtC){
        Deque<Integer> curDeque = mapList[curR][curC];
        Deque<Integer> nxtDeque = mapList[nxtR][nxtC];
        if(curDeque.size() + nxtDeque.size() >= 4){
            return -1;
        }
        while(!curDeque.isEmpty()){
            int cur = (color == 0) ? curDeque.pollFirst() : curDeque.pollLast();
            loc[cur][0] = nxtR;
            loc[cur][1] = nxtC;
            nxtDeque.addLast(cur);
        }
        return 1;
    }

    public static int changeDir(int curD){
        if(curD == 1) return 2;
        if(curD == 2) return 1;
        if(curD == 3) return 4;
        return 3;
    }
}
