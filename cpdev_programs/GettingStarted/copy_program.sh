#!/bin/bash
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"
PROJECT_DIR="$HOME/esp/espBSc/main"

xxd -i -n program_data $SCRIPT_DIR/build/GettingStarted.xcp > xcp_data.h
xxd -i -n dcp_data $SCRIPT_DIR/build/GettingStarted.dcp > dcp_data.h

mv xcp_data.h $PROJECT_DIR
mv dcp_data.h $PROJECT_DIR