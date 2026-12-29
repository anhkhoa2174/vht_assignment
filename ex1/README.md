# ex1 — Đồng bộ SFN

Mở terminal tại thư mục `ex1`, biên dịch:

```bash
gcc -o gNodeB gNodeB.c
gcc -o ue ue.c
```

Chạy `./gNodeB` trong một terminal và `./ue` trong terminal khác. UE mặc định nghe UDP port `5001`; có thể truyền port khác, ví dụ `./ue 5002`. gNodeB gửi MIB mỗi 80 ms; UE cập nhật SFN mỗi 10 ms và đồng bộ lại theo MIB.
