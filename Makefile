build/.upload_timestamp: build/.compile_timestamp
	arduino-cli upload -p /dev/ttyUSB0 --fqbn esp32:esp32:esp32 wol.ino --input-dir=build/
	touch $@

build/.compile_timestamp: wol.ino webui.h
	arduino-cli compile -v --fqbn esp32:esp32:esp32 wol.ino --output-dir=build/
	touch $@

webui.h: webui.html
	python html_to_header.py $< $@


watch:
	arduino-cli monitor -p /dev/ttyUSB0 --config 115200


sync:
	rsync -avh --checksum --ignore-times --progress -e "ssh -i $$HOME/.ssh/archlab_ed25519" --exclude='build' --exclude='.git' \
		/home/alegria/Programming/wol/ alegria@192.168.1.69:/home/alegria/Programming/wol

remote: sync
	ssh alegria@192.168.1.69 -i $$HOME/.ssh/archlab_ed25519 "cd /home/alegria/Programming/wol && make"


clean:
	rm -rf build/ .*timestamp*

.PHONY: watch sync remote clean

