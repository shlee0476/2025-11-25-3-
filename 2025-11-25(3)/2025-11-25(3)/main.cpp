#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int is_duplicate(int arr[6], int count, int num) {
    int i;
    for (i = 0; i < count; i++) {
        if (arr[i] == num) {
            return 1;
        }
    }
    return 0;
}

void generate_lotto(int lotto[6]) {
    int i, num;
    srand((unsigned int)time(NULL));

    for (i = 0; i < 6; i++) {
        do {
            num = (rand() % 45) + 1;
        } while (is_duplicate(lotto, i, num));
        lotto[i] = num;
    }
}

void input_lotto(int user[6]) {
    int i;
    printf("로또 번호 6개를 입력하세요 (1-45): \n");
    for (i = 0; i < 6; i++) {
        printf("번호 %d: ", i + 1);
        scanf("%d", &user[i]);

        if (user[i] < 1 || user[i] > 45) {
            printf("오류: 번호는 1부터 45 사이여야 합니다. 다시 입력해주세요.\n");
            i--;
            continue;
        }

        if (is_duplicate(user, i, user[i])) {
            printf("오류: 중복된 번호입니다. 다시 입력해주세요.\n");
            i--;
            continue;
        }
    }
}

void sort_numbers(int arr[6]) {
    int i, j, temp;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int check_winning(int lotto[6], int user[6]) {
    int i, j;
    int matches = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            if (lotto[i] == user[j]) {
                matches++;
                break;
            }
        }
    }
    return matches;
}

void print_result(int matches) {
    printf("일치하는 번호 개수: %d개\n", matches);

    switch (matches) {
    case 6:
        printf(">>> 1등 당첨!!! <<<\n");
        break;
    case 5:
        printf(">>> 3등 당첨! <<<\n");
        break;
    case 4:
        printf(">>> 4등 당첨! <<<\n");
        break;
    case 3:
        printf(">>> 5등 당첨! <<<\n");
        break;
    default:
        printf(">>> 아쉽습니다. 다음 기회에... <<<\n");
        break;
    }
}

int main() {
    int computer_lotto[6];
    int user_lotto[6];
    int match_count;
    int i;

    printf("===== 로또 6/45 당첨 프로그램 =====\n");

    generate_lotto(computer_lotto);
    input_lotto(user_lotto);

    sort_numbers(computer_lotto);
    sort_numbers(user_lotto);

    match_count = check_winning(computer_lotto, user_lotto);

    printf("\n===================================\n");

    printf("컴퓨터 당첨 번호: ");
    for (i = 0; i < 6; i++) {
        printf("%02d ", computer_lotto[i]);
    }
    printf("\n");

    printf("사용자 입력 번호: ");
    for (i = 0; i < 6; i++) {
        printf("%02d ", user_lotto[i]);
    }
    printf("\n");

    printf("===================================\n");

    print_result(match_count);

    return 0;
}