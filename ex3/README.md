# ex3 - Paging với tải lớn

Giống ex2, nhưng AMF tự gửi Paging liên tục, `ue_id` chạy lần lượt từ 0 đến 999 rồi lặp lại.

```bash
gcc -o gNodeB gNodeB.c
gcc -o amf amf.c
gcc -o ue ue.c
```

Mỗi lệnh một terminal, chạy theo thứ tự:

```bash
./gNodeB
./ue 5001 5
./amf
```

AMF nghỉ 2 ms giữa hai lần gửi, chạy thử được khoảng 450 bản tin/giây, gNodeB không bị đầy hàng đợi.

Khác ex2:

- gNodeB và UE đọc hết bản tin đang chờ trong mỗi vòng 10 ms, ex2 chỉ đọc 1 bản tin.
- Hàng đợi ở gNodeB tăng từ 100 lên 1000. Mỗi bản tin chờ tối đa 640 ms nên 500 bản tin/giây cần khoảng 320 chỗ.
