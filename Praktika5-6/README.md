# LinuxPraktika5-6
Загрузка заголовков ядра:
"sudo apt install build-essential linux-headers-$(uname -r)"

Собираем модуль: "make"

Загружаем модуль: "sudo insmod simple_driver.ko"

Смотрим major номер: "cat /proc/devices | grep Simple-driver"

Создаем файл устройства: "sudo mknod /dev/simple-driver c (здесь major номер) 0 && sudo chmod 666 /dev/simple-driver"

Проверка: "cat /dev/simple-driver"

Выгрузка модуля: "sudo rmmod simple_driver && sudo rm -f /dev/simple-driver"
