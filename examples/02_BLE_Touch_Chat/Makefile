.PHONY: all test clean
all:
	python3 tools/check_firmware.py
test:
	python3 tools/test_ble_host.py
	python3 tools/test_chat_host.py
clean:
	rm -rf build
