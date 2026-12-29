#!/bin/bash
if [ "$#" -ne 3 ]; then echo "ERROR: не 3 аргумента"; exit 1; fi
FILE=$1
SEARCH=$2
REPLACE=$3
if [ ! -f "$FILE" ]; then echo "ERROR: Файл $FILE не найден!"; exit 1; fi
if ! grep -q "$SEARCH" "$FILE"; then echo "ERROR: Слово '$SEARCH' не найдено в файле $FILE!"; exit 1; fi
sed -i "s|$SEARCH|$REPLACE|g" "$FILE"
SIZE=$(stat -c%s "$FILE")
DATE=$(date -r "$FILE" +"%Y-%m-%d %H:%M")
HASH=$(sha256sum "$FILE" | awk '{print $1}')
echo "$FILE - $SIZE - $DATE - $HASH - sha256" >> src/files.log
echo "Ok."
