#include <unistd.h>
#include <random>
#include <cstdint>

void f1(int fdp) {

  int quant = rand() % 10;
  uint32_t a = 1;
  uint32_t b = 1;
  for (int i = 0; i < quant; ++i) {
    char encoded[4];
    uint32_t c = (a + b);
    int j = 0;
    while (c > 0) {
      s = c % 10;
      char[j] = s;
      j++;
      c /= 10;
    }
    
    write(fdp, );
    a = b;
    b = c;
  }



}


int main() {
  long fdp[2];
  if (pipe(fdp) == -1) {
    return 1;
  }

  int process_id1 = fork();
  if (process_id1 < 0) {
    return 1;
  }

  if (process_id1 == 0) { //producer
    close(fdp[0]);
    f1(fdp);
    close(fdp[1]);
    
    return 0;
  }
  close(fdp[1]);
  int process_id2 = fork();
  if (process_id2 < 0) {
    return 1;
  }
  if (process_id1 == 0) { //consumer
    close(fdp[1]);
    f2();
    close(fdp[0]);
    return 0;
  }
  close(fdp[0]);
  wait(nullptr);
  return 0;
}
