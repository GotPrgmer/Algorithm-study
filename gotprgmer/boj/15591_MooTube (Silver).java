import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.*;

// 좋아할 만한 영상?
// 모든 동영상에 대한 연관 동영상 리스트
// 현재 보고있는 영상과 연관성이 높은 동영상 추천
// USADO는 두 뎡상끼리 얼마나 가까운지 측정하는 단위
// N-1개의 영상 쌍을 골라서 직접 두 쌍의 유사도를 계산
// 플로이드 와샬일듯?
public class Main {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));


        String str = br.readLine();
        StringTokenizer st = new StringTokenizer(str);
        int N = Integer.parseInt(st.nextToken());
        int Q = Integer.parseInt(st.nextToken());
        // N x N 배열을 만들고
        List<int[]>[] adj = new ArrayList[N+1];
        for(int i=0;i<=N;i++){
            adj[i] = new ArrayList<>();
        }

        // N-1개 반복문 돌고
        for(int i=0;i<N-1;i++){
            str = br.readLine();
            st = new StringTokenizer(str);
            int p = Integer.parseInt(st.nextToken());
            int q = Integer.parseInt(st.nextToken());
            int r = Integer.parseInt(st.nextToken());
            adj[p].add(new int[]{q, r});
            adj[q].add(new int[]{p, r});
        }
        List<Integer> ansList = new ArrayList<>();

        // bfs 돌리기
        for(int i=0;i<Q;i++){
            str = br.readLine();
            st = new StringTokenizer(str);
            int k = Integer.parseInt(st.nextToken());
            int v = Integer.parseInt(st.nextToken());
            ansList.add(bfs(v, adj, k));
        }
        for (Integer integer : ansList) {
            System.out.println(integer);
        }

        // 정점 a에서 다른 정점까지의 USADO 중 최솟값을 갱신 -> 플로이드 와샬

    }
    public static int bfs(int s, List<int[]>[] adj, int k){
        Queue<Integer> q = new ArrayDeque<>();
        Set<Integer> set = new HashSet<>();
        q.add(s);
        set.add(s);
        int ans = 0;
        while(!q.isEmpty()){
            int cur = q.poll();
            ans += 1;
            // 인접한 애들 순회
            for(int[] nxt:adj[cur]){
                int nxtPoint = nxt[0];
                int nxtUSADO = nxt[1];
                if(nxtUSADO >= k && !set.contains(nxtPoint)){
                    q.add(nxtPoint);
                    set.add(nxtPoint);
                }
            }

        }
        return ans - 1;
    }
}
