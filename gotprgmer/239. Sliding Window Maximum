// 값과 해당 값의 원본 배열 인덱스를 저장하는 클래스
class Item {
    int idx;
    int value;

    Item(int idx, int value) {
        this.idx = idx;
        this.value = value;
    }
}

class Solution {
    public int[] maxSlidingWindow(int[] nums, int k) {
        // 문제: 크기가 k인 슬라이딩 윈도우를 이동시키면서
        // 각 구간의 최댓값을 구해야 함

        // 1. 완전탐색
        // 각 구간마다 k개의 원소를 모두 탐색하여 최댓값을 구함
        // 윈도우 개수: n - k + 1
        // 시간복잡도: O(k * (n - k + 1))
        // 최악의 경우 O(n^2)

        // 2. 최적화
        // 우선순위 큐(최대 힙)를 사용하여 최댓값을 빠르게 조회
        // 매번 k개를 다시 탐색하지 않고 새로운 원소만 추가
        // 단, 윈도우 범위를 벗어난 원소가 남아 있을 수 있으므로
        // 인덱스를 함께 저장하여 유효한 원소인지 검사

        // 우선순위 큐에 원소가 최대 n개까지 쌓일 수 있으므로
        // 삽입/삭제: O(log n), 최댓값 조회: O(1)
        // 전체 시간복잡도: O(n log n)
        // 공간복잡도: O(n)

        // 슬라이딩 윈도우 개수만큼 결과 배열 생성
        int[] ans = new int[nums.length - k + 1];

        // 값(value)을 기준으로 내림차순 정렬
        // 가장 큰 값을 가진 Item이 큐의 맨 앞에 위치
        PriorityQueue<Item> pq = new PriorityQueue<>(
            (a, b) -> Integer.compare(b.value, a.value)
        );

        // 최초 윈도우를 구성하는 k개의 원소 삽입
        for (int i = 0; i < k; i++) {
            pq.add(new Item(i, nums[i]));
        }

        // 최초 윈도우의 최댓값 저장
        ans[0] = pq.peek().value;

        // 다음 결과를 저장할 인덱스
        int cnt = 1;

        // 윈도우를 오른쪽으로 한 칸씩 이동
        for (int i = k; i < nums.length; i++) {

            // 새로운 원소를 우선순위 큐에 추가
            pq.add(new Item(i, nums[i]));

            // 현재 윈도우의 시작 인덱스
            // 윈도우 범위: [i - (k - 1), i]
            // 범위를 벗어난 원소를 제거하고 최댓값 반환
            Item curItem = pollWithDelete(pq, i - (k - 1));

            // 현재 윈도우의 최댓값 저장
            ans[cnt++] = curItem.value;
        }

        return ans;
    }

    // 현재 윈도우에 포함되는 최댓값을 반환하는 메서드
    // tail: 현재 윈도우의 시작 인덱스
    public Item pollWithDelete(PriorityQueue<Item> pq, int tail) {

        while (true) {
            // 우선순위 큐에서 가장 큰 값을 가진 원소 조회
            Item curItem = pq.peek();

            // 현재 윈도우 범위에 포함된다면
            // 해당 원소가 유효한 최댓값이므로 반복 종료
            if (curItem.idx >= tail) {
                break;
            }
            else {
                // 윈도우 시작 인덱스보다 작은 경우
                // 이미 범위를 벗어난 원소이므로 제거
                pq.poll();
            }
        }

        // 현재 윈도우에 포함되는 최댓값 반환
        return pq.peek();
    }
}