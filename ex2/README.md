# ex2 - Mô phỏng Paging

Mở terminal tại thư mục `ex2`, biên dịch:

```bash
gcc -o gNodeB gNodeB.c
gcc -o amf amf.c
gcc -o ue ue.c
```

Chạy trong các terminal riêng, theo thứ tự:

```bash
./gNodeB
./ue 5001 1
./amf
```

Trong AMF, nhập `UE_ID CN_DOMAIN` rồi Enter, ví dụ `1 100`. Có thể chạy thêm UE với cặp port/ID khác, ví dụ `./ue 5002 2`. gNodeB nhận NGAP Paging qua TCP port `6000`, rồi gửi RRC Paging qua UDP tới UE theo SFN phù hợp.
