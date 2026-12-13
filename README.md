# Hệ Phân Tán – Bài tập

Bài tập thực hành môn Hệ Phân Tán. Mỗi bài là một project độc lập, có README riêng ghi cách chạy.

| Chương | Bài                                                   | Công nghệ                     | Chủ đề                                |
| ------ | ----------------------------------------------------- | ----------------------------- | ------------------------------------- |
| 1      | [kvss](Chuong-1/kvss)                                 | Python, TCP socket, Wireshark | Interface, giao thức text             |
| 1      | [k8s-microservices-lab](Chuong-1/k8s-microservices-lab) | Kubernetes, YAML            | Kiến trúc microservices               |
| 2      | [chat-room](Chuong-2/chat-room)                       | Node.js, Express, Socket.IO   | Trao đổi thông tin realtime           |
| 2      | [netem-video](Chuong-2/netem-video)                   | Bash, Python, NetEm           | Ảnh hưởng của mạng tới streaming      |
| 2      | [rabbitmq-rpc](Chuong-2/rabbitmq-rpc)                 | Java, RabbitMQ                | RPC qua message queue                 |
| 3      | [arp-lab](Chuong-3/arp-lab)                           | Docker, tshark, Wireshark     | Phân giải địa chỉ ARP                 |
| 3      | [dns-lab](Chuong-3/dns-lab)                           | Docker, BIND9                 | Hệ thống phân giải tên miền DNS       |
| 4      | [java-sync](Chuong-4/java-sync)                       | Java (`synchronized`, Lock)   | Đồng bộ đa luồng trong Java           |
| 4      | [c-pthread](Chuong-4/c-pthread)                       | C, POSIX `pthread`            | Đoạn găng, Mutex, Fine Lock, Deadlock |

## Cấu trúc

```
Chuong-N/
├── README.md        # tóm tắt chương + danh sách bài
├── BaoCao_*.md/pdf  # báo cáo
└── <ten-bai>/       # mỗi bài một project
```
