# Style C: launcher (round PLAY, icon tiles, chips) and touch buttons (thin rings, white icons).
# Exec'd by apply.py with edit(), brand and src in scope.
SRC = brand / 'src'
edit('runtime/ios/app.mm', [
    ('static UIColor* PESLime() { return [UIColor colorWithRed:0.776 green:1.0 blue:0.239 alpha:1]; }',
     'static UIColor* PESLime() { return [UIColor colorWithRed:0.31 green:0.85 blue:1.0 alpha:1]; }   // Golazo 360 accent'),
    ('    _chooseISO.frame = CGRectZero;\n    _modsButton.frame = CGRectZero;\n}\n',
     '    _chooseISO.frame = CGRectZero;\n    _modsButton.frame = CGRectZero;\n    [self golazoLayoutC];\n}\n'),
    ('- (void)viewDidLayoutSubviews\n{',
     (SRC / 'LauncherC.inc').read_text() + '\n- (void)viewDidLayoutSubviews\n{'),
])
T = (SRC / 'touch_edits.txt').read_text().split('\n=====\n')
assert len(T) % 2 == 0
edit('runtime/ios/touch.mm',
     [('    CGColorRef Picked() { return [UIColor colorWithRed:1.0 green:0.85 blue:0.3 alpha:1.0].CGColor; }\n',
       '    CGColorRef Picked() { return [UIColor colorWithRed:1.0 green:0.85 blue:0.3 alpha:1.0].CGColor; }\n' + (SRC / 'TouchIcons.inc').read_text())]
     + [(T[i] + '\n', T[i + 1] + '\n') for i in range(0, len(T), 2)])
