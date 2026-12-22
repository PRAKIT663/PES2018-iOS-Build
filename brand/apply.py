#!/usr/bin/env python3
"""Golazo 360 branding over jamesmith97/pes2018-ios @ 7a2abe4f (GPL-3.0-only).

Run from the source root: python3 <this repo>/brand/apply.py <this repo>/brand
Every replacement must match exactly once, so a moved upstream source fails the
build instead of shipping a half-branded app. Credits to the original authors stay.
"""
import shutil, sys
from pathlib import Path

brand = Path(sys.argv[1]).resolve()
src = Path('.').resolve()

def edit(rel, pairs):
    p = src / rel
    s = p.read_text()
    for old, new in pairs:
        n = s.count(old)
        if n != 1:
            raise SystemExit(f'{rel}: expected 1 match, found {n}: {old[:70]!r}')
        s = s.replace(old, new)
    p.write_text(s)

# Name and bundle identifier (installs beside the original app).
edit('cmake/ios/Info.plist.in', [
    ('<key>CFBundleName</key><string>PES2018</string>', '<key>CFBundleName</key><string>Golazo360</string>'),
    ('<key>CFBundleDisplayName</key><string>PES2018</string>', '<key>CFBundleDisplayName</key><string>Golazo 360</string>'),
])
edit('cmake/ios.cmake', [
    ('set(PES17_IOS_BUNDLE_ID "com.pes2018.recomp"', 'set(PES17_IOS_BUNDLE_ID "com.prakit663.golazo360"'),
])

# Icons and the launcher poster.
for f in ('AppIcon60x60@2x.png', 'AppIcon60x60@3x.png', 'AppIcon76x76@2x.png'):
    shutil.copyfile(brand / 'icon' / f, src / 'cmake/ios/icon' / f)
shutil.copyfile(brand / 'AppIcon-1024.png', src / 'cmake/ios/Assets.xcassets/AppIcon.appiconset/AppIcon-1024.png')
shutil.copyfile(brand / 'launcher.jpg', src / 'runtime/ios/pes2018-launcher.jpg')
# The second poster the CMake list bundles (a PNG): the same artwork.
shutil.copyfile(brand / 'launcher-poster.png', src / 'runtime/ios/21923050-BFD1-418F-9D89-1C07A63062E0.png')

# Own activation (same issuer and code system as the owner's Naruto builds) in place of JPCPhone.key.
shutil.copyfile(brand / 'GolazoActivation.h', src / 'runtime/ios/GolazoActivation.h')
shutil.copyfile(brand / 'golazo-activation.png', src / 'runtime/ios/golazo-activation.png')

ME = 'https://github.com/PRAKIT663/PES2018-iOS-Build'
edit('runtime/ios/app.mm', [
    ('#import "license.h"\n', '#import "license.h"\n#import "GolazoActivation.h"\nstatic bool g_golazoActivated = false;\n'),
    # PLAY: own activation instead of the JPCPhone.key file and the original owner's key server.
    ('    NSString* why = nil, * expires = nil;\n    if (!PESHasValidKeyAt(nil, &why, nil, &expires)) { [self askForKey:why]; return; }\n',
     '    if (!g_golazoActivated) {\n'
     '        __weak PESViewController* weakSelf = self;\n'
     '        NRActivate(self, ^{\n'
     '            PESViewController* strong = weakSelf;\n'
     '            if (!strong) return;\n'
     '            if (strong.presentedViewController) [strong dismissViewControllerAnimated:NO completion:nil];\n'
     '            g_golazoActivated = true;\n'
     '            [strong playGame];\n'
     '        });\n'
     '        return;\n'
     '    }\n'
     '    NSString* expires = @"never";\n'
     '    _keyTimeChecked = true;\n'
     '    _keyOnlineChecked = true;\n'),
    # No contact with the original owner's servers: own (empty) store, no presence, no chat.
    ('static NSString* const kStoreBase = @"https://raw.githubusercontent.com/jamesmith97/pes2018-ios/main/store/";',
     'static NSString* const kStoreBase = @"https://raw.githubusercontent.com/PRAKIT663/PES2018-iOS-Build/main/store/";'),
    ('@"https://api.github.com/repos/jamesmith97/pes2018-ios/releases?per_page=100"',
     '@"https://api.github.com/repos/PRAKIT663/PES2018-Release/releases?per_page=100"'),
    ('    [_launcher addSubview:_chatButton];\n', '    [_launcher addSubview:_chatButton];\n    _chatButton.hidden = YES;\n'),
    ('    [_launcher addSubview:_keyButton];\n', '    [_launcher addSubview:_keyButton];\n    _keyButton.hidden = YES;\n'),
    ('@"https://forms.gle/YtxskdnsfgXaP5dC7"', f'@"{ME}/issues"'),
    ('@"https://discord.gg/mgdzhVtR"', f'@"{ME}"'),
    # Branding on screen; credits stay.
    ('    _brand.text = @"PES 2018";', '    _brand.text = @"Golazo 360";'),
    ('    version.text = @"PES2018 Launcher v1.0.0 (Thai) · iOS";', '    version.text = @"Golazo 360 v1.0.0 (Thai) · iOS";'),
    ('        @"PES2018 Launcher v1.0.0 (Thai) · Native iOS Port\\n"\n         @"by JPCPhone\\n\\n"',
     '        @"Golazo 360 v1.0.0 (Thai) · ปรับแต่งโดย PRAKIT663\\n"\n         @"พื้นฐานจาก PES2018 iOS Port by JPCPhone (GPL-3.0)\\n\\n"'),
    ('alertControllerWithTitle:@"เกี่ยวกับ PES2018"', 'alertControllerWithTitle:@"เกี่ยวกับ Golazo 360"'),
    ('On My iPhone → PES2018', 'On My iPhone → Golazo 360'),
    ('File Sharing → PES2018', 'File Sharing → Golazo 360'),
])
exec((brand / 'src' / 'style_c.py').read_text())
s = (src / 'runtime/ios/app.mm').read_text()
for gone in ('jamesmith97', 'forms.gle', 'discord.gg'):
    if gone in s:
        raise SystemExit(f'app.mm still names {gone}')
print('Golazo 360 branding applied')
