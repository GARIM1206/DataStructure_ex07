#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define V 10          // 정점의 개수
#define E 20          // 간선의 개수
#define INF 999999    // 무한대 값 (충분히 큰 값)


void dijkstra(int graph[V][V], int start, int dist[V]) {
    int visited[V] = { 0 };

    // 1. 거리 배열 초기화
    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[start] = 0; // 시작점은 거리 0

    // 2. V-1번 반복하여 최단 거리 계산
    for (int i = 0; i < V - 1; i++) {
        int min = INF, u = -1;

        // 3. 현재까지 방문하지 않은 정점 중 최단 거리가 가장 짧은 정점 u 선택
        for (int j = 0; j < V; j++)
            if (!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }

        // 더 이상 도달 가능한 정점이 없으면 종료
        if (u == -1)
            break;

        visited[u] = 1; // 정점 u 방문 처리

        // 4. u와 인접한 정점들의 최단 거리 갱신 (Relaxation)
        for (int v = 0; v < V; v++) {
            // (v가 미방문) && (u->v 간선 존재) && (u를 거쳐 v로 가는 경로가 더 짧음)
            if (!visited[v] && graph[u][v] != 0 && dist[u] != INF && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
        }
    }
}

int main() {
    int graph[V][V] = { 0 }; // 그래프 초기화 (0: 간선 없음)

    // 난수 생성기 초기화
    srand((unsigned int)time(NULL));

    // 1. 무작위 그래프 생성 (V=10, E=20, 가중치 1~9의 무방향 그래프)
    int edges = 0;
    while (edges < E) {
        int u = rand() % V;
        int v = rand() % V;

        if (u != v && graph[u][v] == 0) {
            int w = rand() % 9 + 1; // 1~9 사이의 무작위 가중치
            graph[u][v] = graph[v][u] = w; // 무방향 그래프
            edges++;
        }
    }

    // 2. 생성된 그래프 (인접 행렬) 출력
    printf("==========================================\n");
    printf("      === 생성된 그래프 (인접 행렬) ===\n");
    printf("==========================================\n");
    printf("  |");
    for (int i = 0; i < V; i++) {
        printf("%4d ", i + 1); // 1-based 정점 번호 출력
    }
    printf("\n");
    printf("--|");
    for (int i = 0; i < V; i++) {
        printf("-----");
    }
    printf("\n");
    for (int i = 0; i < V; i++) {
        printf("%d |", i + 1); // 1-based 정점 번호 출력
        for (int j = 0; j < V; j++) {
            printf("%4d ", graph[i][j]); // 간선 가중치 (0: 간선 없음)
        }
        printf("\n");
    }

    // 3. 모든 정점 쌍의 최단 거리 계산 및 출력 (총 45쌍: V(V-1)/2)
    printf("\n==========================================\n");
    printf("  === 모든 정점 쌍의 최단거리 (정점 1~10) ===\n");
    printf("  (INF: %d, 연결 끊김)\n", INF);
    printf("==========================================\n");

    int pair_count = 0;
    // 모든 정점 i를 시작점으로 설정하고 다익스트라 실행
    for (int i = 0; i < V; i++) {
        int dist[V];
        dijkstra(graph, i, dist);

        // 정점 쌍 (i, j)의 최단 거리 출력 (j > i 인 쌍만 출력)
        for (int j = i + 1; j < V; j++) {
            pair_count++;
            printf("(%2d, %2d): ", i + 1, j + 1); // 1-based 정점 번호 출력
            if (dist[j] == INF)
                printf("INF (연결 끊김)\n");
            else
                printf("%d\n", dist[j]);
        }
    }

    printf("\n총 %d쌍의 최단 경로 계산 완료.\n", pair_count);

    return 0;
}