$TTL    604800
@       IN      SOA     ns1.ds.soict.hust.com. admin.ds.soict.hust.com. (
                  4     ; Serial
             604800     ; Refresh
              86400     ; Retry
            2419200     ; Expire
             604800 )   ; Negative Cache TTL
;
; name servers - NS records
     IN      NS      ns1.ds.soict.hust.com.
     IN      NS      ns2.ds.soict.hust.com.

; name servers - A records
ns1.ds.soict.hust.com.          IN      A       192.168.1.20
ns2.ds.soict.hust.com.          IN      A       192.168.1.21

; 192.168.1.0/24 - A records
host1.ds.soict.hust.com.        IN      A      192.168.1.100
host2.ds.soict.hust.com.        IN      A      192.168.1.101
host3.ds.soict.hust.com.        IN      A      192.168.1.102
