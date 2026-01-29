gcc main.c \
 -I"$(brew --prefix openssl@3)/include" \
  -L"$(brew --prefix openssl@3)/lib" \
 -lssl -lcrypto \
 -o main
