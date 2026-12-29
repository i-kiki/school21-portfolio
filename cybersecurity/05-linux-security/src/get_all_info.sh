#!/bin/bash
# get_all_info.sh - сбор основной информации о системе

# все действия только от root
if [ "$(id -u)" -ne 0 ]; then
    echo "Ошибка: запусти скрипт от root (sudo $0)" >&2
    exit 1
fi

# работаем в папке скрипта, чтобы результат не зависел от места запуска
cd "$(dirname "$(readlink -f "$0")")" || exit 1

OUT="info"
ARCHIVE="OS_RESULT.tar"

# установка пакетов без интерактивных вопросов
export DEBIAN_FRONTEND=noninteractive
apt-get update -qq
apt-get install -y cowsay sl

{
    echo "===== Версия операционной системы ====="
    cat /etc/os-release
    echo
    echo "===== Версия ядра ====="
    uname -srv
    echo
    echo "===== Установленные пакеты ====="
    dpkg -l
    echo
    echo "===== Запущенные процессы ====="
    ps aux
    echo
    echo "===== Открытые порты (TCP: LISTEN, UDP: UNCONN) ====="
    ss -tulpn
} > "$OUT" 2>&1

# архив с одним файлом info, временный файл удаляем
rm -f "$ARCHIVE"
tar -cf "$ARCHIVE" "$OUT" && rm -f "$OUT"

echo "Готово: $ARCHIVE"
