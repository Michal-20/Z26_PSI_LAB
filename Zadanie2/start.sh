#!/bin/bash
# Uzycie: ./start.sh <strata_klienta_%> <strata_serwera_%>
docker compose up --build -d
docker exec z34_udp_client tc qdisc add dev eth0 root netem loss $1%
docker exec z34_udp_server tc qdisc add dev eth0 root netem loss $2%
docker compose logs -f | tee klient$1_serwer$2.log &
docker wait z34_udp_client
docker compose down
wait
