#!/usr/bin/env bash
#
# Build the Japanese documentation subset (home page + Get Started) for ESP32.
#
# The full ``build-docs -l ja`` entry point cannot be used yet: the installed
# esp-docs CLI only accepts ``en`` and ``zh_CN``, and a full build also runs
# Doxygen plus a dummy IDF project. This script calls the same ``sphinx-build``
# front end that ``build-docs`` uses, with ``docs/ja/conf.py`` (which imports
# ``docs/conf_common.py`` and drops the API-generation extensions).
#
# Output: docs/_build/ja/esp32/html  (gitignored, do not commit)
#
#   pip install -r tools/requirements/requirements.docs.txt
#   # Japanese blockdiag labels need a CJK font, for example:
#   sudo apt-get install -y fonts-noto-cjk libcairo2
#   ./docs/build_ja_html.sh
#
# Set ESP_DOCS_HTML_BASEURL to the GitHub Pages origin (no trailing path
# beyond the repository), for example https://USER.github.io/esp-idf
# Internal links are relative and work without that variable.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
export IDF_PATH="${IDF_PATH:-$ROOT}"
export LC_ALL="${LC_ALL:-C.UTF-8}"
export LANG="${LANG:-C.UTF-8}"
export BUILDDIR="${BUILDDIR:-$ROOT/docs/_build/ja/esp32}"
mkdir -p "$BUILDDIR"

CONFIG_DIR="$(python3 -c 'import esp_docs, os; print(os.path.dirname(esp_docs.__file__))')"

cd "$BUILDDIR"
python3 -u -m sphinx.cmd.build \
    -b html \
    -d "$BUILDDIR/doctrees" \
    -t esp32 \
    -D "idf_target=esp32" \
    -D "config_dir=${CONFIG_DIR}" \
    -D "doxyfile_dir=${ROOT}/docs" \
    -D "project_path=${ROOT}" \
    "$ROOT/docs/ja" \
    "$BUILDDIR/html"

touch "$BUILDDIR/html/.nojekyll"
echo "Japanese HTML: $BUILDDIR/html/index.html"
