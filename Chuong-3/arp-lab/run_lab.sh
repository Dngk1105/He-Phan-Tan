#!/bin/bash
# Chay tu thu muc arp-lab: bash run_lab.sh
cd "$(dirname "$0")"
docker compose up -d --build >/dev/null 2>&1
A="docker compose exec -T machineA"; B="docker compose exec -T machineB"
run(){ echo "root@$1:~# ${*:3}"; $2 bash -c "${*:3}"; }
echo "### Bang ARP may A truoc khi xoa"
run machineA "$A" "arp -a"
run machineA "$A" "ip neigh flush all"
run machineB "$B" "ip neigh flush all"
run machineA "$A" "arp -a; echo '(bang ARP rong)'"
rm -f capture/*.pcapng
$A bash -c "tshark -i eth0 -w /capture/arp_A.pcapng -a duration:8 >/dev/null 2>&1" &
$B bash -c "tshark -i eth0 -w /capture/arp_B.pcapng -a duration:8 >/dev/null 2>&1" &
sleep 2
echo "### Ping tu A den B"
run machineA "$A" "ping -c 3 192.168.1.11"
wait
echo "### Goi ARP bat duoc tren B"
run machineB "$B" "tshark -r /capture/arp_B.pcapng -Y arp"
echo "### Goi ARP bat duoc tren A"
run machineA "$A" "tshark -r /capture/arp_A.pcapng -Y arp"
echo "### Chi tiet ARP request (tren B)"
run machineB "$B" "tshark -r /capture/arp_B.pcapng -Y 'arp.opcode==1' -V -O eth,arp | grep -v '^Frame' | sed -n '1,40p'"
echo "### Chi tiet ARP reply (tren A)"
run machineA "$A" "tshark -r /capture/arp_A.pcapng -Y 'arp.opcode==2' -V -O eth,arp | sed -n '1,40p'"
echo "### Bang ARP may A sau khi ping"
run machineA "$A" "arp -a"
run machineA "$A" "ip a show eth0 | grep ether"
run machineB "$B" "ip a show eth0 | grep ether"
