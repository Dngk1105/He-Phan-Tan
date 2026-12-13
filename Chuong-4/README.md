# Chương 4 – Đồng bộ hóa

- [java-sync](java-sync) – Đồng bộ đa luồng trong Java (`synchronized` và `ReentrantLock`):
  - Biên dịch: `cd java-sync && javac *.java`
  - Chạy Câu 1 (không đồng bộ): `java Main without-sync 20`
  - Chạy Câu 2 (`synchronized`): `java Main with-sync 10`
  - Chạy Câu 3 (`ReentrantLock`): `java Main with-lock 10`
- [c-pthread](c-pthread) – Lập trình song song với đoạn găng bằng C `pthread`:
  - `simple.c` (Câu 4): `gcc -pthread simple.c -o simple.exe && ./simple.exe`
  - `without-lock.c` (Câu 5): `gcc -pthread without-lock.c -o without-lock.exe && ./without-lock.exe 50 10000`
  - `naive-lock.c` (Câu 6): `gcc -O0 -pthread naive-lock.c -o naive-lock.exe && ./naive-lock.exe 100`
  - `mutex-lock-banking.c` (Câu 7): `gcc -pthread mutex-lock-banking.c -o mutex-lock-banking.exe && ./mutex-lock-banking.exe 50 10000`
  - `fine-locking-bank.c` (Câu 8): `gcc -pthread fine-locking-bank.c -o fine-locking-bank.exe && ./fine-locking-bank.exe 10 100000`
  - `benchmark-coarse-vs-fine.c` (Câu 8 – đo chuẩn): `gcc -O2 -pthread benchmark-coarse-vs-fine.c -o benchmark-coarse-vs-fine.exe && ./benchmark-coarse-vs-fine.exe fine 8 100000`
  - `deadlocks-test.c` (Câu 9): `gcc -pthread deadlocks-test.c -o deadlocks-test.exe && ./deadlocks-test.exe` (chương trình sẽ deadlock)
- Báo cáo: [btth_chuong4.docx](btth_chuong4.docx)
