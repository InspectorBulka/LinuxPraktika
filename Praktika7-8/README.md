# LinuxPraktika7-8
Компиляция файлов: "gcc -Wall -Wextra -O0 -g -o server server.c && gcc -Wall -Wextra -O0 -g -o client client.c"

Файл, который будет передоваться: "printf 'Hello from server file!\n' > source.txt"

Запуск сервера в первом терминале: "strace -f -tt -T -s 200 -e trace=network,openat,read -o server.strace ./server 8080"

Запуск клиента во втором терминале и запрос файла: "./client 127.0.0.1 8080 source.txt received.txt"

Проверка файла: "cat received.txt"

Просмотр логов сервера: "cat server.strace"
