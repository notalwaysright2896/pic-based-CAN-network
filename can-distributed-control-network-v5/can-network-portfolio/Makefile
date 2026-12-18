CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -pedantic
TEST_BIN := build/test_can_protocol
PT100_TEST_BIN := build/test_pt100_cvd
SIM_BIN := build/test_can_network

.PHONY: test simulate timing clean

test: $(TEST_BIN) $(PT100_TEST_BIN)
	./$(TEST_BIN)
	./$(PT100_TEST_BIN)

simulate: $(SIM_BIN) timing
	./$(SIM_BIN)

timing:
	python3 tests/simulation/check_can_timing.py

$(TEST_BIN): firmware/pic18f2580/common/can_protocol.c \
             firmware/pic18f2580/common/can_protocol.h \
             tests/test_can_protocol.c
	mkdir -p build
	$(CC) $(CFLAGS) -Ifirmware/pic18f2580/common \
		firmware/pic18f2580/common/can_protocol.c \
		tests/test_can_protocol.c -o $(TEST_BIN)

clean:
	rm -rf build

$(SIM_BIN): tests/simulation/test_can_network.c
	mkdir -p build
	$(CC) $(CFLAGS) $< -o $(SIM_BIN)

$(PT100_TEST_BIN): firmware/pic18f2580/common/pt100_cvd.c \
                   firmware/pic18f2580/common/pt100_cvd.h tests/test_pt100_cvd.c
	mkdir -p build
	$(CC) $(CFLAGS) -Ifirmware/pic18f2580/common \
		firmware/pic18f2580/common/pt100_cvd.c tests/test_pt100_cvd.c -lm -o $(PT100_TEST_BIN)
