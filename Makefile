.DEFAULT_GOAL := all
ARCH := $(shell dpkg --print-architecture)
TARGET ?= target
COVERAGE_TOOLCHAIN ?= nightly-2025-06-24
export COVERAGE_TOOLCHAIN
export RUSTFLAGS ?= -Dwarnings
export RUSTDOCFLAGS ?= -Dwarnings

.PHONY: deps all quality lint static-analysis docs test platform-verify coverage
all: deps
	cargo build --locked --offline

deps:
	cargo fetch --locked --target "$(shell rustc -vV | sed -n 's/^host: //p')"

quality: lint static-analysis docs

lint:
	cargo fmt --all -- --check
	shellcheck scripts/*.sh

static-analysis: deps
	cargo clippy --locked --offline --all-targets -- -D warnings
	$(CC) -std=c11 -Wall -Wextra -Werror -Irust/jitter-adapter/include -fsyntax-only tests/abi_smoke.c

docs: deps
	cargo doc --locked --offline --no-deps
	mkdir -p build/docs
	doxygen Doxyfile

test: all
	cargo test --locked --offline --all-targets
	$(CC) -std=c11 -Wall -Wextra -Werror -Irust/jitter-adapter/include tests/abi_smoke.c -ldl -o $(TARGET)/abi_smoke
	$(TARGET)/abi_smoke "$(CURDIR)/$(TARGET)/debug/librptadv_jitter_adapter.so"

platform-verify: deps
ifeq ($(ARCH),amd64)
	sh scripts/coverage.sh --run
else
	$(MAKE) test
endif
	sh scripts/package-check.sh

coverage:
	sh scripts/coverage.sh --verify
