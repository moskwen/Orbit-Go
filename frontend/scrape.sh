#!/bin/sh
set -e
if [ ! -x /tmp/orbit-scrape ]; then
    cp scrape-armhf /tmp/orbit-scrape.part
    chmod +x /tmp/orbit-scrape.part
    mv /tmp/orbit-scrape.part /tmp/orbit-scrape
fi
exec /tmp/orbit-scrape "$1" "$2"
