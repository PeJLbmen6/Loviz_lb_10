//#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//#include <stdlib.h>
//#include <time.h>
//#include <windows.h>
//#include <queue>
//#include <limits.h>
//
//using namespace std;
//
//
//void BFSD_weighted(int** G, int numG, int* dist, int s) {
//    queue<int> q;
//    int v;
//
//    q.push(s);
//    dist[s] = 0;
//
//    while (!q.empty()) {
//        v = q.front();
//        q.pop();
//        printf("%3d", v);
//
//        for (int i = 0; i < numG; i++) {
//            // вместо G[v][i] == 1 проверяем G[v][i] > 0
//            // и прибавляем не 1, а вес ребра
//            if (G[v][i] > 0 && dist[i] == -1) {
//                q.push(i);
//                dist[i] = dist[v] + G[v][i];  // Учитываем вес ребра
//            }
//        }
//    }
//    printf("\nРасстояния от вершины %d до:", s);
//    for (int i = 0; i < numG; i++) {
//        printf("\n%3d : %3d", i, dist[i]);
//    }
//    printf("\n");
//}
//
//// Задание 2: Функция для вычисления эксцентриситета вершины
//int vertex_eccentricity(int** G, int numG, int vertex) {
//    int* dist = (int*)malloc(numG * sizeof(int));
//    for (int i = 0; i < numG; i++) dist[i] = -1;
//
//    // Вычисляем расстояния от текущей вершины
//    queue<int> q;
//    q.push(vertex);
//    dist[vertex] = 0;
//
//    while (!q.empty()) {
//        int v = q.front();
//        q.pop();
//
//        for (int i = 0; i < numG; i++) {
//            if (G[v][i] > 0 && dist[i] == -1) {
//                q.push(i);
//                dist[i] = dist[v] + G[v][i];
//            }
//        }
//    }
//
//    // Находим максимальное расстояние (эксцентриситет)
//    int max_dist = 0;
//    for (int i = 0; i < numG; i++) {
//        if (dist[i] > max_dist && dist[i] != -1) {
//            max_dist = dist[i];
//        }
//    }
//
//    free(dist);
//    return max_dist;
//}
//
//// Задание 2: Определение радиуса, диаметра, центральных и периферийных вершин
//void analyze_graph(int** G, int numG) {
//    int* ecc = (int*)malloc(numG * sizeof(int));
//    int radius = INT_MAX;
//    int diameter = 0;
//
//    printf("\nАнализ графа\n");
//
//    // Вычисляем эксцентриситеты всех вершин
//    printf("\nЭксцентриситеты вершин:\n");
//    for (int i = 0; i < numG; i++) {
//        ecc[i] = vertex_eccentricity(G, numG, i);
//        printf("Вершина %2d: %d\n", i, ecc[i]);
//
//        if (ecc[i] < radius) radius = ecc[i];
//        if (ecc[i] > diameter) diameter = ecc[i];
//    }
//
//    printf("\nРадиус графа: %d\n", radius);
//    printf("Диаметр графа: %d\n", diameter);
//
//    // Находим центральные вершины
//    printf("\nЦентральные вершины (эксцентриситет = радиус): ");
//    int has_central = 0;
//    for (int i = 0; i < numG; i++) {
//        if (ecc[i] == radius) {
//            if (has_central) printf(", ");
//            printf("%d", i);
//            has_central = 1;
//        }
//    }
//    if (!has_central) printf("нет");
//
//    // Находим периферийные вершины
//    printf("\nПериферийные вершины (эксцентриситет = диаметр): ");
//    int has_peripheral = 0;
//    for (int i = 0; i < numG; i++) {
//        if (ecc[i] == diameter) {
//            if (has_peripheral) printf(", ");
//            printf("%d", i);
//            has_peripheral = 1;
//        }
//    }
//    if (!has_peripheral) printf("нет");
//
//    printf("\n");
//    free(ecc);
//}
//
//int main() {
//    SetConsoleOutputCP(1251);
//    SetConsoleCP(1251);
//
//    int** G;
//    int* dist;
//    int numG;
//    int current;
//
//    srand(time(NULL));
//
//    printf("Количество вершин в графе: ");
//    scanf("%d", &numG);
//
//    G = (int**)malloc(numG * sizeof(int*));
//    dist = (int*)malloc(numG * sizeof(int));
//
//    for (int i = 0; i < numG; i++) {
//        G[i] = (int*)malloc(numG * sizeof(int));
//    }
//
//    // Задание 1: Генерация неориентированного взвешенного графа
//    printf("\nГенерация неориентированного взвешенного графа\n");
//    for (int i = 0; i < numG; i++) {
//        for (int j = 0; j < numG; j++) {
//            if (i == j) {
//                G[i][j] = 0;  // Нет петли
//            }
//            else if (i < j) {
//                // Генерируем случайный вес от 0 до 5 (0 - нет ребра)
//                int weight = rand() % 6;
//                G[i][j] = weight;
//                G[j][i] = weight;  // Граф неориентированный
//            }
//        }
//    }
//
//    printf("\nМатрица смежности (веса ребер):\n");
//    for (int i = 0; i < numG; i++) {
//        for (int j = 0; j < numG; j++) {
//            printf("%3d", G[i][j]);
//        }
//        printf("\n");
//    }
//
//    // Инициализируем массив расстояний
//    for (int i = 0; i < numG; i++) {
//        dist[i] = -1;
//    }
//
//    printf("\nВведите номер стартовой вершины (0..%d): ", numG - 1);
//    scanf("%d", &current);
//
//    printf("\nПоиск расстояний (взвешенный граф)\n");
//    printf("Порядок обхода вершин:");
//    BFSD_weighted(G, numG, dist, current);
//
//    // Задание 2: Анализ графа
//    analyze_graph(G, numG);
//
//    // Освобождение памяти
//    for (int i = 0; i < numG; i++) {
//        free(G[i]);
//    }
//    free(G);
//    free(dist);
//
//    printf("\nНажмите Enter для выхода");
//    getchar();
//    getchar();
//
//    return 0;
//}




#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <queue>
#include <limits.h>

using namespace std;

void BFSD_weighted(int** G, int numG, int* dist, int s) {
    queue<int> q;
    int v;

    q.push(s);
    dist[s] = 0;

    while (!q.empty()) {
        v = q.front();
        q.pop();
        printf("%3d", v);

        for (int i = 0; i < numG; i++) {
            if (G[v][i] > 0 && dist[i] == -1) {
                q.push(i);
                dist[i] = dist[v] + G[v][i];
            }
        }
    }
    printf("\nРасстояния от вершины %d до:", s);
    for (int i = 0; i < numG; i++) {
        printf("\n%3d : %3d", i, dist[i]);
    }
    printf("\n");
}

int vertex_eccentricity(int** G, int numG, int vertex) {
    int* dist = (int*)malloc(numG * sizeof(int));
    for (int i = 0; i < numG; i++) dist[i] = -1;

    queue<int> q;
    q.push(vertex);
    dist[vertex] = 0;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int i = 0; i < numG; i++) {
            if (G[v][i] > 0 && dist[i] == -1) {
                q.push(i);
                dist[i] = dist[v] + G[v][i];
            }
        }
    }

    int max_dist = 0;
    for (int i = 0; i < numG; i++) {
        if (dist[i] > max_dist && dist[i] != -1) {
            max_dist = dist[i];
        }
    }

    free(dist);
    return max_dist;
}

void analyze_graph(int** G, int numG) {
    int* ecc = (int*)malloc(numG * sizeof(int));
    int radius = INT_MAX;
    int diameter = 0;

    printf("\nАнализ графа\n");

    printf("\nЭксцентриситеты вершин:\n");
    for (int i = 0; i < numG; i++) {
        ecc[i] = vertex_eccentricity(G, numG, i);
        printf("Вершина %2d: %d\n", i, ecc[i]);

        if (ecc[i] < radius) radius = ecc[i];
        if (ecc[i] > diameter) diameter = ecc[i];
    }

    printf("\nРадиус графа: %d\n", radius);
    printf("Диаметр графа: %d\n", diameter);

    printf("\nЦентральные вершины (эксцентриситет = радиус): ");
    int has_central = 0;
    for (int i = 0; i < numG; i++) {
        if (ecc[i] == radius) {
            if (has_central) printf(", ");
            printf("%d", i);
            has_central = 1;
        }
    }
    if (!has_central) printf("нет");

    printf("\nПериферийные вершины (эксцентриситет = диаметр): ");
    int has_peripheral = 0;
    for (int i = 0; i < numG; i++) {
        if (ecc[i] == diameter) {
            if (has_peripheral) printf(", ");
            printf("%d", i);
            has_peripheral = 1;
        }
    }
    if (!has_peripheral) printf("нет");

    printf("\n");
    free(ecc);
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int** G;
    int* dist;
    int numG;
    int current;
    int graph_type;  // 1 - неориентированный, 2 - ориентированный

    srand(time(NULL));

    printf("Количество вершин в графе: ");
    scanf("%d", &numG);

    printf("\nВыберите тип графа:\n");
    printf("1 - Неориентированный \n");
    printf("2 - Ориентированный \n");
    printf("Ваш выбор (1 или 2): ");
    scanf("%d", &graph_type);

    G = (int**)malloc(numG * sizeof(int*));
    dist = (int*)malloc(numG * sizeof(int));

    for (int i = 0; i < numG; i++) {
        G[i] = (int*)malloc(numG * sizeof(int));
    }

    // Заполнение матрицы смежности
    printf("\nГенерация графа\n");
    if (graph_type == 1) {
        printf("Тип: НЕОРИЕНТИРОВАННЫЙ\n");
        // Неориентированный граф (симметричная матрица)
        for (int i = 0; i < numG; i++) {
            for (int j = 0; j < numG; j++) {
                if (i == j) {
                    G[i][j] = 0;
                }
                else if (i < j) {
                    int weight = rand() % 6;  // Вес от 0 до 5
                    G[i][j] = weight;
                    G[j][i] = weight;  // Симметрия
                }
            }
        }
    }
    else {
        printf("Тип: ОРИЕНТИРОВАННЫЙ\n");
        // Ориентированный граф (несимметричная матрица)
        for (int i = 0; i < numG; i++) {
            for (int j = 0; j < numG; j++) {
                if (i == j) {
                    G[i][j] = 0;
                }
                else {
                    // Для ориентированного графа каждое ребро генерируется отдельно
                    int weight = rand() % 6;  // Вес от 0 до 5
                    G[i][j] = weight;
                    // НЕ копируем в обратную сторону!
                }
            }
        }
    }

    printf("\nМатрица смежности (веса ребер):\n");
    for (int i = 0; i < numG; i++) {
        for (int j = 0; j < numG; j++) {
            printf("%3d", G[i][j]);
        }
        printf("\n");
    }

    // Инициализируем массив расстояний
    for (int i = 0; i < numG; i++) {
        dist[i] = -1;
    }

    printf("\nВведите номер стартовой вершины (0..%d): ", numG - 1);
    scanf("%d", &current);

    printf("\nПоиск расстояний BFS (взвешенный граф)\n");
    printf("Порядок обхода вершин:");
    BFSD_weighted(G, numG, dist, current);

    // Анализ графа
    analyze_graph(G, numG);

    // Освобождение памяти
    for (int i = 0; i < numG; i++) {
        free(G[i]);
    }
    free(G);
    free(dist);

    printf("\nНажмите Enter для выхода...");
    getchar();
    getchar();

    return 0;
}