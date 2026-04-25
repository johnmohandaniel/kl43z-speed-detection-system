#!/bin/bash

LOGFILE="SpeedLog.log"
DBFILE="Database.txt"

# Ensure database file exists
if [ ! -f "$DBFILE" ]; then
    touch "$DBFILE"
fi

while true; do

    # Get last ID from log
    LAST_LOG_LINE=$(grep -E "^[0-9]+:[0-9]+:[0-9]+" "$LOGFILE" | tail -1 | tr -d '\r')
    SPEEDLOG_LASTID=$(echo "$LAST_LOG_LINE" | cut -d':' -f1 | tr -d '\r')
    SPEEDLOG_LASTID="${SPEEDLOG_LASTID//[^0-9]/}"

    # Get last ID from database
    LAST_DB_LINE=$(tail -1 "$DBFILE" | tr -d '\r')
    DATABASE_LASTID=$(echo "$LAST_DB_LINE" | cut -d':' -f1 | tr -d '\r')
    DATABASE_LASTID="${DATABASE_LASTID//[^0-9]/}"

    # Default to 0 if empty
    if [ -z "$DATABASE_LASTID" ]; then
        DATABASE_LASTID=0
    fi

    # Process new entries
    if [ ! -z "$SPEEDLOG_LASTID" ] && [ "$SPEEDLOG_LASTID" -gt "$DATABASE_LASTID" ]; then

        START=$((DATABASE_LASTID + 1))
        END=$SPEEDLOG_LASTID

        for (( i=START; i<=END; i++ )); do

            LINE=$(grep -E "^${i}:[0-9]+:[0-9]+" "$LOGFILE" | tr -d '\r')

            ID=$(echo "$LINE"    | cut -d':' -f1 | tr -d '\r')
            SPEED=$(echo "$LINE" | cut -d':' -f2 | tr -d '\r')
            LIMIT=$(echo "$LINE" | cut -d':' -f3 | tr -d '\r')

            # Keep numeric values only
            ID="${ID//[^0-9]/}"
            SPEED="${SPEED//[^0-9]/}"
            LIMIT="${LIMIT//[^0-9]/}"

            DV=$((SPEED - LIMIT))

            # Fine calculation
            if [ "$DV" -lt 10 ]; then
                FINE=0
            elif [ "$DV" -lt 20 ]; then
                FINE=50
            elif [ "$DV" -lt 30 ]; then
                FINE=100
            else
                FINE=$((100 + 10 * (DV - 30)))
            fi

            # Save record in the right format
            echo "${ID}:${SPEED}:${LIMIT}:${FINE}" >> "$DBFILE"
        done
    fi

    sleep 10
done