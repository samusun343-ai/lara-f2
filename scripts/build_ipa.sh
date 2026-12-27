#!/bin/bash
set -euo pipefail

rm -rf build/
mkdir -p build

echo "Build Started!"
echo

# Keep the raw xcodebuild output in build/xcodebuild.log (the workflow uploads
# it for PRs) and stream the pretty output at the same time. On failure, print
# the actual compiler/linker errors: xcpretty alone swallows them, which made
# CI builds fail with exit 65 and no visible diagnostics.
set +e
xcodebuild \
  -project lara.xcodeproj \
  -scheme lara \
  -configuration Debug \
  -sdk iphoneos \
  -arch arm64e \
  CODE_SIGNING_ALLOWED=NO \
  CODE_SIGNING_REQUIRED=NO \
  CODE_SIGN_IDENTITY="" \
  CODE_SIGN_ENTITLEMENTS="Config/lara.entitlements" \
  archive \
  -archivePath "$PWD/build/lara.xcarchive" 2>&1 | tee build/xcodebuild.log | xcpretty
RC=${PIPESTATUS[0]}
set -e

if [ "$RC" -ne 0 ]; then
  echo
  echo "xcodebuild failed (exit $RC). Compiler/linker errors:"
  grep -nE "error: |fatal error: |Undefined symbol|ld: " build/xcodebuild.log | head -40 || true
  echo "----- raw log tail -----"
  tail -60 build/xcodebuild.log || true
  exit "$RC"
fi

APP_PATH="$PWD/build/lara.xcarchive/Products/Applications/lara.app"
if [ ! -d "$APP_PATH" ]; then
  echo "Missing app at $APP_PATH"
  exit 1
fi
rm -rf "$PWD/build/Payload"
mkdir -p "$PWD/build/Payload"
cp -R "$APP_PATH" "$PWD/build/Payload/"

plutil -replace UIFileSharingEnabled -bool YES "$PWD/build/Payload/lara.app/Info.plist"

if ! command -v ldid >/dev/null 2>&1; then
  echo "ERROR: ldid not installed. Install with: brew install ldid" >&2
  exit 1
fi
ldid -SConfig/lara.entitlements "$PWD/build/Payload/lara.app/lara"
(cd "$PWD/build" && /usr/bin/zip -qry lara.ipa Payload)

echo
echo "build successful!"
echo "ipa at: build/lara.ipa"
exit 0
