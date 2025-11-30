#include <stdio.h>
#include <stdlib.h>

int iabs(int x) { return (x < 0) ? -x : x; }

struct point_t {
    int x;
    int y;
};

struct triangle_t {
    struct point_t pts[3];
};

int double_square(struct triangle_t tr) {
    return iabs((tr.pts[0].x * (tr.pts[1].y - tr.pts[2].y)) +
                (tr.pts[1].x * (tr.pts[2].y - tr.pts[0].y)) +
                (tr.pts[2].x * (tr.pts[0].y - tr.pts[1].y)));
}

int main() {
    int res;
    struct triangle_t tr;
    for (int i = 0; i < 3; i++) {
        printf("input %d point: ", i);
        res = scanf("%d%d", &tr.pts[i].x, &tr.pts[i].y);
        if (res != 2) {
            printf("%s\n", "Wrong input");
            abort();
        }
        printf("\n");
    }
    int double_square_res = double_square(tr);
    printf("%d\n", double_square_res);

    return 0;
}
