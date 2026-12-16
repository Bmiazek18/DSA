#include <cstdio>
#include <algorithm>
#include <cstring>

using namespace std;

void solve() {
    const long long INF = 1000000000000000000LL;

    int num_vertices, num_edges;
    if (scanf("%d %d", &num_vertices, &num_edges) != 2) return;

    int* edge_u = new int[num_edges];
    int* edge_v = new int[num_edges];
    long long* edge_weight = new long long[num_edges];
    
    int* adj_head = new int[num_vertices + 1];
    int* adj_to = new int[2 * num_edges];
    int* adj_next = new int[2 * num_edges];
    memset(adj_head, -1, (num_vertices + 1) * sizeof(int));

    int current_edge_index = 0;
    for (int i = 0; i < num_edges; ++i) {
        scanf("%d %d %lld", &edge_u[i], &edge_v[i], &edge_weight[i]);
        if (edge_u[i] < 1 || edge_u[i] > num_vertices || edge_v[i] < 1 || edge_v[i] > num_vertices || edge_u[i] == edge_v[i]) continue;
        
        adj_to[current_edge_index] = edge_v[i];
        adj_next[current_edge_index] = adj_head[edge_u[i]];
        adj_head[edge_u[i]] = current_edge_index++;
        
        adj_to[current_edge_index] = edge_u[i];
        adj_next[current_edge_index] = adj_head[edge_v[i]];
        adj_head[edge_v[i]] = current_edge_index++;
    }

    int* vertex_color = new int[num_vertices + 1];
    memset(vertex_color, -1, (num_vertices + 1) * sizeof(int));
    int* bfs_queue = new int[num_vertices + 1];
    
    for (int i = 1; i <= num_vertices; ++i) {
        if (vertex_color[i] == -1) {
            int queue_front = 0, queue_back = 0;
            vertex_color[bfs_queue[queue_back++] = i] = 0;
            
            while (queue_front < queue_back) {
                int current_vertex = bfs_queue[queue_front++];
                for (int e = adj_head[current_vertex]; e != -1; e = adj_next[e]) {
                    if (vertex_color[adj_to[e]] == -1) { 
                        vertex_color[adj_to[e]] = 1 - vertex_color[current_vertex]; 
                        bfs_queue[queue_back++] = adj_to[e]; 
                    }
                }
            }
        }
    }

    int* bipartite_id = new int[num_vertices + 1];
    int size_left = 0, size_right = 0;
    for (int i = 1; i <= num_vertices; ++i) {
        bipartite_id[i] = (vertex_color[i] == 0) ? ++size_left : ++size_right;
    }

    if (size_left == 0 || size_right == 0) { 
        printf("0\n"); 
        delete[] edge_u; delete[] edge_v; delete[] edge_weight; 
        delete[] adj_head; delete[] adj_to; delete[] adj_next; 
        delete[] vertex_color; delete[] bfs_queue; delete[] bipartite_id;
        return; 
    }

    bool partitions_swapped = (size_left > size_right);
    int rows_count = partitions_swapped ? size_right : size_left;
    int cols_count = partitions_swapped ? size_left : size_right;
    
    long long* cost_matrix = new long long[(rows_count + 1) * (cols_count + 1)];
    memset(cost_matrix, 0, (rows_count + 1) * (cols_count + 1) * sizeof(long long));

    for (int i = 0; i < num_edges; ++i) {
        int u = edge_u[i], v = edge_v[i];
        if (vertex_color[u] == vertex_color[v]) continue;
        
        int row_idx = bipartite_id[u], col_idx = bipartite_id[v];
        if (vertex_color[u] == 1) swap(row_idx, col_idx);
        if (partitions_swapped) swap(row_idx, col_idx);
        
        if (-edge_weight[i] < cost_matrix[row_idx * (cols_count + 1) + col_idx]) {
            cost_matrix[row_idx * (cols_count + 1) + col_idx] = -edge_weight[i];
        }
    }

    long long *row_potential = new long long[rows_count + 1]();
    long long *col_potential = new long long[cols_count + 1]();
    int *col_match = new int[cols_count + 1]();
    int *prev_col = new int[cols_count + 1]();
    long long *min_slack = new long long[cols_count + 1];
    bool *col_visited = new bool[cols_count + 1];

    for (int i = 1; i <= rows_count; ++i) {
        col_match[0] = i; 
        int current_col = 0;
        fill(min_slack, min_slack + cols_count + 1, INF);
        fill(col_visited, col_visited + cols_count + 1, false);
        
        do {
            col_visited[current_col] = true;
            int current_row = col_match[current_col];
            int next_col = 0;
            long long bottleneck_diff = INF;
            long long* current_row_costs = &cost_matrix[current_row * (cols_count + 1)];
            
            for (int j = 1; j <= cols_count; ++j) {
                if (!col_visited[j]) {
                    long long current_slack = current_row_costs[j] - row_potential[current_row] - col_potential[j];
                    if (current_slack < min_slack[j]) { 
                        min_slack[j] = current_slack; 
                        prev_col[j] = current_col; 
                    }
                    if (min_slack[j] < bottleneck_diff) { 
                        bottleneck_diff = min_slack[j]; 
                        next_col = j; 
                    }
                }
            }
            
            for (int j = 0; j <= cols_count; ++j) {
                if (col_visited[j]) { 
                    row_potential[col_match[j]] += bottleneck_diff; 
                    col_potential[j] -= bottleneck_diff; 
                } else {
                    min_slack[j] -= bottleneck_diff;
                }
            }
            current_col = next_col;
        } while (col_match[current_col] != 0);
        
        do { 
            int next_col_in_path = prev_col[current_col]; 
            col_match[current_col] = col_match[next_col_in_path]; 
            current_col = next_col_in_path; 
        } while (current_col != 0);
    }

    long long total_max_weight = 0;
    for (int j = 1; j <= cols_count; ++j) {
        if (col_match[j]) {
            total_max_weight += -cost_matrix[col_match[j] * (cols_count + 1) + j];
        }
    }
    printf("%lld\n", total_max_weight);

    delete[] edge_u; delete[] edge_v; delete[] edge_weight; 
    delete[] adj_head; delete[] adj_to; delete[] adj_next;
    delete[] vertex_color; delete[] bfs_queue; delete[] bipartite_id; 
    delete[] cost_matrix; delete[] row_potential; delete[] col_potential;
    delete[] col_match; delete[] prev_col; delete[] min_slack; delete[] col_visited;
}

int main() {
    int test_cases;
    if (scanf("%d", &test_cases) != 1) return 0;
    while (test_cases-- > 0) solve();
    return 0;
}
