#include <stdio.h>
#include <string.h>

#define MAX 30

struct character {
char surname[30];
char name[30];
int height;
int weight;
int age;
char hair[30];
};

int utf8len(const char *s) {
int n = 0;
for (; *s; s++) {
if (((unsigned char)*s & 0xC0) != 0x80) n++;
}
return n;
}

void pad(const char *s, int width) {
printf("%s", s);
for (int i = utf8len(s); i < width; i++) {
printf(" ");
}
}

int main(void) {
struct character group[MAX];
int n = 0;
char buffer[256];

while (n < MAX && fgets(buffer, sizeof(buffer), stdin) != NULL) {
    if (buffer[0] == '\n' || buffer[0] == '\r' || buffer[0] == '\0') {
        continue;
    }

    if (sscanf(buffer, "%29s %29s %d %d %d %29s",
               group[n].surname, group[n].name, &group[n].height,
               &group[n].weight, &group[n].age, group[n].hair) == 6) {
        n++;
    }
}

if (n == 0) {
    printf("Список порожній\n");
    return 1;
}

for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - 1 - i; j++) {
        if (group[j].age < group[j + 1].age) {
            struct character temp = group[j];
            group[j] = group[j + 1];
            group[j + 1] = temp;
        }
    }
}

pad("№", 4);
pad("Прізвище", 14);
pad("Ім’я", 12);
pad("Зріст", 7);
pad("Маса", 6);
pad("Вік", 5);
pad("Колір волосся", 18);
printf("\n");

for (int i = 0; i < n; i++) {
    printf("%-4d", i + 1);
    pad(group[i].surname, 14);
    pad(group[i].name, 12);
    printf("%-7d%-6d%-5d", group[i].height, group[i].weight, group[i].age);
    pad(group[i].hair, 18);
    printf("\n");
}

return 0;
}