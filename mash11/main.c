#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

#define MAX_LINE 256

/* Структура разделяемой памяти*/
struct shm_data {
    char lines[3][MAX_LINE];
};

/* Объединение для управления семафорами */
union semun {
    int val;
};

//функция для операций над семафорами
void sem_op(int semid, int num, int val) {
    struct sembuf op;
    op.sem_num = num;   // номер семафора
    op.sem_op  = val;   //операция (+1 / -1)
    op.sem_flg = 0;
    semop(semid, &op, 1);
}

int main(int argc, char *argv[]) {

    if (argc < 3) {
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "proc1: %s keyfile 1 src dst\n", argv[0]);
        fprintf(stderr, "proc2: %s keyfile 2\n", argv[0]);
        fprintf(stderr, "proc3: %s keyfile 3\n", argv[0]);
        exit(1);
    }

    // Номер процесса
    int proc = atoi(argv[2]);

    //IPC-ключа
    key_t key = ftok(argv[1], 'I');

    //сегмент разделяемой памяти
    int shmid = shmget(key, sizeof(struct shm_data), IPC_CREAT | 0666);

    // Подключение сегмента к адресному пространству
    struct shm_data *shm = shmat(shmid, NULL, 0);

    /* Создаём 3 семафора:
       0 — для 1-го процесса
       1 — для 2-го процесса
       2 — для 3-го процесса */
    int semid = semget(key, 3, IPC_CREAT | 0666);

    if (proc == 1) {

        union semun arg;
        arg.val = 1;
        semctl(semid, 0, SETVAL, arg);
        arg.val = 0;
        semctl(semid, 1, SETVAL, arg);
        arg.val = 0;
        semctl(semid, 2, SETVAL, arg);

        FILE *src = fopen(argv[3], "r");
        FILE *dst = fopen(argv[4], "w"); 

        char buf[MAX_LINE];
        int n = 1; 

        while (fgets(buf, sizeof(buf), src)) {

            // Ожидаем очереди
            sem_op(semid, 0, -1);

            // Записываем первую строку в разделяемую память
            snprintf(shm->lines[0], MAX_LINE,
                     "%d %d %s", n, getpid(), buf);

            // разрешаем работу 2-му процессу
            sem_op(semid, 1, +1);

            // Ждём, пока 3-й процесс завершит работу
            sem_op(semid, 0, -1);

            // Записываем все 3 строки в файл-результат
            fputs(shm->lines[0], dst);
            fputs(shm->lines[1], dst);
            fputs(shm->lines[2], dst);

            // следующая итерация
            sem_op(semid, 0, +1);

            n++;
        }

        // Закрытие файлов
        fclose(src);
        fclose(dst);

        // Удаление IPC-объектов
        shmdt(shm);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
    }

    if (proc == 2) {
        while (1) {
            // Ожидание сигнала от процесса 1
            sem_op(semid, 1, -1);

            // Добавление pid 2-го процесса
            snprintf(shm->lines[1], MAX_LINE,
                     "%s %d\n", shm->lines[0], getpid());

            // Передаём управление 3-му процессу
            sem_op(semid, 2, +1);
        }
    }

    if (proc == 3) {
        while (1) {
            // Ожидание сигнала от процесса 2
            sem_op(semid, 2, -1);

            // Добавление pid 3-го процесса
            snprintf(shm->lines[2], MAX_LINE,
                     "%s %d\n", shm->lines[0], getpid());

            // Возврат управления 1-му процессу
            sem_op(semid, 0, +1);
        }
    }

    return 0;
}