#!/bin/bash
# setup_linux.sh - пользователи, группы, права, apache2, sudo

# все действия только от root
if [ "$(id -u)" -ne 0 ]; then
    echo "Ошибка: запусти скрипт от root (sudo $0)" >&2
    exit 1
fi

# 1. группы создаём заранее: useradd -g требует существующую группу
getent group default_users >/dev/null || groupadd default_users
getent group secret_users  >/dev/null || groupadd secret_users

# 2. пользователь user с группой default_users
if id user >/dev/null 2>&1; then
    echo "Пользователь user уже существует, добавляю в default_users"
    usermod -aG default_users user
else
    useradd -m -g default_users -s /bin/bash user
fi

# 3. secret_* в группе secret_users, домашние папки 770
for u in secret_agent secret_spy secret_boss; do
    if id "$u" >/dev/null 2>&1; then
        usermod -g secret_users "$u"
    else
        useradd -m -g secret_users -s /bin/bash "$u"
    fi
    chmod 770 "/home/$u"
done

# 4. /var доступна всем (777)
chmod 777 /var

# 5. apache2 и вывод состояния службы в терминал
export DEBIAN_FRONTEND=noninteractive
apt-get update -qq
apt-get install -y apache2
echo "===== Состояние службы apache2 ====="
systemctl status apache2 --no-pager

# 6. sudo без пароля для default_users, запись в /etc/sudoers с проверкой синтаксиса
LINE='%default_users ALL=(ALL) NOPASSWD:ALL'
if ! grep -qxF "$LINE" /etc/sudoers; then
    TMP="$(mktemp)"
    cp /etc/sudoers "$TMP"
    echo "$LINE" >> "$TMP"
    if visudo -cf "$TMP" >/dev/null; then
        install -m 0440 -o root -g root "$TMP" /etc/sudoers
        echo "Строка добавлена в /etc/sudoers"
    else
        echo "Ошибка: sudoers не прошёл проверку, файл не изменён" >&2
    fi
    rm -f "$TMP"
fi
