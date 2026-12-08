#include <stdio.h>

#define MAX 20
#define INF 999

int num_dest, num_neighbors;
char self_router;
char dest_names[MAX];
char neighbor_names[MAX];
int link_cost[MAX];
int advertised_dist[MAX][MAX];

void compute_routing_table() {
    printf("\n--- Router %c Routing Table ---\n", self_router);
    printf("Dest | Min Cost | Next Hop | Cost via Neighbors\n");
    printf("---------------------------------------------------\n");

    for (int d = 0; d < num_dest; d++) {
        if (dest_names[d] == self_router) {
            printf("  %c  |    0     |  Local   | -\n", dest_names[d]);
            continue;
        }

        int min_cost = INF;
        char best_hop = '-';
        int via_cost[MAX];

        for (int n = 0; n < num_neighbors; n++) {
            via_cost[n] = link_cost[n] + advertised_dist[n][d];
            if (via_cost[n] < min_cost) {
                min_cost = via_cost[n];
                best_hop = neighbor_names[n];
            }
        }

        printf("  %c  |   %3d    |    %c     | ", dest_names[d], min_cost, best_hop);
        for (int n = 0; n < num_neighbors; n++) {
            printf("%c:%d ", neighbor_names[n], via_cost[n]);
        }
        printf("\n");
    }
    printf("---------------------------------------------------\n");
}

int main() {
    printf("Enter current router name (e.g., A): ");
    scanf(" %c", &self_router);

    printf("Enter number of destinations: ");
    scanf("%d", &num_dest);

    printf("Enter destination names: ");
    for (int d = 0; d < num_dest; d++) {
        scanf(" %c", &dest_names[d]);
    }

    printf("Enter number of neighbors: ");
    scanf("%d", &num_neighbors);

    for (int n = 0; n < num_neighbors; n++) {
        printf("Enter neighbor %d name and direct link cost: ", n);
        scanf(" %c %d", &neighbor_names[n], &link_cost[n]);
    }

    for (int n = 0; n < num_neighbors; n++) {
        printf("Enter advertised distances from %c to (", neighbor_names[n]);
        for (int d = 0; d < num_dest; d++) {
            printf("%c%s", dest_names[d], d < num_dest - 1 ? " " : "");
        }
        printf("): ");
        for (int d = 0; d < num_dest; d++) {
            scanf("%d", &advertised_dist[n][d]);
        }
    }

    compute_routing_table();

    int n_idx, d_idx, new_dist;
    printf("\nUpdate an advertised distance:\n");
    printf("Select neighbor index (0 to %d): ", num_neighbors - 1);
    scanf("%d", &n_idx);
    printf("Select destination index (0 to %d): ", num_dest - 1);
    scanf("%d", &d_idx);
    printf("Enter new advertised distance from %c to %c: ",
           neighbor_names[n_idx], dest_names[d_idx]);
    scanf("%d", &new_dist);

    advertised_dist[n_idx][d_idx] = new_dist;

    compute_routing_table();

    return 0;
}
