#!/bin/bash
# Chay tu thu muc dns-lab: bash run_lab.sh
cd "$(dirname "$0")"
cp ns1/zones/db.ds.soict.hust.com.orig ns1/zones/db.ds.soict.hust.com
cp ns1/zones/db.192.168.1.orig ns1/zones/db.192.168.1
docker compose down >/dev/null 2>&1
docker compose up -d --build >/dev/null 2>&1 || { echo "compose up FAILED"; exit 1; }
run(){ h=$1; shift; echo "root@$h:~# $*"; docker compose exec -T $h bash -c "$*" 2>&1; }
for s in ns1 ns2; do docker compose exec -T $s bash -c "echo 'OPTIONS=\"-u bind -4\"' > /etc/default/named"; done
echo "### [ns1] Kiem tra cu phap va zone"
run ns1 "cat /etc/default/named"
run ns1 "named-checkconf && echo '(khong co loi)'"
run ns1 "named-checkzone ds.soict.hust.com /etc/bind/zones/db.ds.soict.hust.com"
run ns1 "named-checkzone 1.168.192.in-addr.arpa /etc/bind/zones/db.192.168.1"
echo "### [ns1] Khoi dong BIND"
run ns1 "service named start"
sleep 2
run ns1 "service named status; rndc status | head -12"
run ns1 "ss -lunt | grep ':53 '"
echo "### [ns2] Kiem tra va khoi dong BIND (slave)"
run ns2 "named-checkconf && echo '(khong co loi)'"
run ns2 "service named start"
sleep 4
run ns2 "ls -l /var/cache/bind/"
echo "### [host1] Cau hinh client"
run host1 "ip address show to 192.168.1.0/24"
run host1 "cat /etc/resolv.conf"
echo "### [host1] Truy van forward"
run host1 "nslookup host1"
run host1 "nslookup host2"
echo "### [host2] Truy van reverse"
run host2 "nslookup 192.168.1.100"
run host2 "nslookup 192.168.1.101"
echo "### [host1] Truy van ten mien ngoai (qua forwarders)"
run host1 "nslookup hust.edu.vn | tail -4"
echo "### Tat ns1, client van phan giai duoc nho ns2"
run ns1 "service named stop"
run host1 "nslookup host2"
run ns1 "service named start"
sleep 2
echo "### Cau 13: them host3 (192.168.1.102) vao DNS"
run ns1 "sed -i 's/ 3     ; Serial/ 4     ; Serial/' /etc/bind/zones/db.ds.soict.hust.com && echo 'host3.ds.soict.hust.com.        IN      A      192.168.1.102' >> /etc/bind/zones/db.ds.soict.hust.com"
run ns1 "sed -i 's/ 3         ; Serial/ 4         ; Serial/' /etc/bind/zones/db.192.168.1 && echo '102  IN      PTR     host3.ds.soict.hust.com.  ; 192.168.1.102' >> /etc/bind/zones/db.192.168.1"
run ns1 "named-checkzone ds.soict.hust.com /etc/bind/zones/db.ds.soict.hust.com"
run ns1 "named-checkzone 1.168.192.in-addr.arpa /etc/bind/zones/db.192.168.1"
run ns1 "rndc reload"
sleep 4
run ns2 "dig @192.168.1.21 ds.soict.hust.com SOA +short"
run host1 "nslookup host3"
run host1 "nslookup 192.168.1.102 192.168.1.21"
