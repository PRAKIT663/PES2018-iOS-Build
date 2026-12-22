// Golazo 360 launcher, style C: the title centred, a round PLAY in the middle, status chips at the
// top right and the menu as a row of icon tiles. Runs after the original layout; while no game is
// installed (or an install or download is running) the original install page stays as it was.
static UILabel* GolazoChip(UIView* parent, NSInteger tag)
{
    UILabel* chip = (UILabel*)[parent viewWithTag:tag];
    if (!chip) {
        chip = [UILabel new];
        chip.tag = tag;
        chip.textAlignment = NSTextAlignmentCenter;
        chip.clipsToBounds = YES;
        [parent addSubview:chip];
    }
    return chip;
}

- (void)golazoLayoutC
{
    const CGRect bounds = _launcher.bounds;
    const CGFloat w = CGRectGetWidth(bounds), h = CGRectGetHeight(bounds);
    if (w < 1 || h < 1) return;
    const UIEdgeInsets safe = self.view.safeAreaInsets;
    const CGFloat scale = MIN(1.45, MAX(0.72, MIN(w / 896.0, h / 414.0)));
    const CGFloat edgeX = MAX(10.0 * scale, safe.left + 7.0 * scale);
    const CGFloat edgeRight = MAX(10.0 * scale, safe.right + 7.0 * scale);
    const CGFloat edgeTop = MAX(7.0 * scale, safe.top + 5.0 * scale);
    const CGFloat edgeBottom = MAX(7.0 * scale, safe.bottom + 5.0 * scale);
    const BOOL busy = g_installing.load() || g_importingDisc.load() || _downloadManager.isRunning || _downloadManager.isPaused;
    const BOOL styleC = !_playButton.hidden && !busy;

    UIColor* cyan = [UIColor colorWithRed:0.31 green:0.85 blue:1.0 alpha:1];
    UIColor* tileIcon = [UIColor colorWithRed:0.50 green:0.84 blue:1.0 alpha:1];
    UILabel* subtitle = (UILabel*)[_launcher viewWithTag:1702];
    UILabel* version = (UILabel*)[_launcher viewWithTag:1703];
    UIView* accent = [_launcher viewWithTag:1704];
    UILabel* mem = (UILabel*)[_launcher viewWithTag:1705];
    UILabel* credit = (UILabel*)[_launcher viewWithTag:1706];
    UILabel* caption = GolazoChip(_launcher, 1790);
    UILabel* ready = GolazoChip(_launcher, 1791);
    UILabel* rate = GolazoChip(_launcher, 1792);

    // The menu: SF Symbols with the title under the icon (style C) or beside it (install page).
    NSArray<UIButton*>* tiles = @[_settingsButton, _filesButton, _saveButton, _patchStoreButton, _updateButton, _aboutButton, _bugReportButton];
    NSArray<NSString*>* symbols = @[@"gearshape", @"folder", @"externaldrive", @"puzzlepiece.extension", @"arrow.triangle.2.circlepath", @"info.circle", @"ladybug"];
    NSArray<NSString*>* titles = @[@"ตั้งค่า", @"ไฟล์เกม", @"เซฟ", @"แพทช์", @"อัปเดต", @"เกี่ยวกับ", @"แจ้งบั๊ก"];
    static int lastStyle = -1; static CGFloat lastScale = 0;
    if (lastStyle != (int)styleC || lastScale != scale) {
        lastStyle = (int)styleC; lastScale = scale;
        for (NSUInteger i = 0; i < tiles.count; i++) {
            UIButtonConfiguration* cfg = [UIButtonConfiguration plainButtonConfiguration];
            UIImageSymbolConfiguration* sc = [UIImageSymbolConfiguration configurationWithPointSize:(styleC ? 22.0 : 13.0) * scale weight:UIImageSymbolWeightMedium];
            cfg.image = [[UIImage systemImageNamed:symbols[i] withConfiguration:sc] imageWithTintColor:(i == 6 ? [UIColor colorWithRed:1.0 green:0.72 blue:0.42 alpha:1] : tileIcon)
                                                                                         renderingMode:UIImageRenderingModeAlwaysOriginal];
            cfg.imagePlacement = styleC ? NSDirectionalRectEdgeTop : NSDirectionalRectEdgeLeading;
            cfg.imagePadding = (styleC ? 7.0 : 5.0) * scale;
            cfg.baseForegroundColor = UIColor.whiteColor;
            cfg.contentInsets = NSDirectionalEdgeInsetsMake(2, 2, 2, 2);
            UIFont* font = [UIFont systemFontOfSize:MAX(9.0, (styleC ? 11.0 : 12.0) * scale) weight:UIFontWeightSemibold];
            NSDictionary* attrs = @{NSFontAttributeName: font, NSForegroundColorAttributeName: [UIColor colorWithRed:0.80 green:0.86 blue:0.94 alpha:1]};
            cfg.attributedTitle = [[NSAttributedString alloc] initWithString:titles[i] attributes:attrs];
            cfg.titleLineBreakMode = NSLineBreakByClipping;
            tiles[i].configuration = cfg;
        }
    }

    for (UIView* v in @[caption, ready, rate]) v.hidden = !styleC;
    accent.hidden = styleC;
    if (!styleC) {
        _brand.text = @"Golazo 360";
        _brand.textAlignment = NSTextAlignmentLeft;
        _downloadPanel.hidden = NO;
        mem.backgroundColor = UIColor.clearColor;
        mem.layer.borderWidth = 0;
        return;
    }
    _downloadPanel.hidden = YES;

    // Top line: what the port is on the left, the chips on the right.
    subtitle.textAlignment = NSTextAlignmentLeft;
    subtitle.font = [UIFont systemFontOfSize:MAX(9.0, 11.5 * scale) weight:UIFontWeightMedium];
    subtitle.textColor = [UIColor colorWithRed:0.62 green:0.71 blue:0.84 alpha:1];
    const CGFloat chipH = 24.0 * scale, chipGap = 7.0 * scale, chipY = edgeTop + 8.0 * scale;
    subtitle.frame = CGRectMake(edgeX + 14.0 * scale, chipY, w * 0.4, chipH);
    NSUserDefaults* d = NSUserDefaults.standardUserDefaults;
    NSString* res = [d stringForKey:@"resolution"] ?: @"native";
    NSString* resName = [res isEqualToString:@"sharp"] ? @"720p+FSR" : [res isEqualToString:@"performance"] ? @"540p" : @"720p";
    ready.text = @"●  ไฟล์เกมพร้อม";
    ready.textColor = [UIColor colorWithRed:0.43 green:1.0 blue:0.70 alpha:1];
    rate.text = [NSString stringWithFormat:@"%@ · %@ fps", resName, [d stringForKey:@"framerate"] ?: @"60"];
    rate.textColor = [UIColor colorWithRed:0.62 green:0.71 blue:0.84 alpha:1];
    CGFloat x = w - edgeRight - 6.0 * scale;
    for (UILabel* chip in @[mem, rate, ready]) {
        chip.font = [UIFont systemFontOfSize:MAX(8.5, 10.5 * scale) weight:UIFontWeightSemibold];
        chip.textAlignment = NSTextAlignmentCenter;
        chip.backgroundColor = [UIColor colorWithWhite:1 alpha:0.06];
        chip.layer.borderWidth = 1;
        chip.layer.borderColor = [UIColor colorWithWhite:1 alpha:0.10].CGColor;
        chip.layer.cornerRadius = chipH / 2.0;
        chip.clipsToBounds = YES;
        const CGFloat cw = ceil([chip sizeThatFits:CGSizeMake(w, chipH)].width) + 22.0 * scale;
        x -= cw;
        chip.frame = CGRectMake(x, chipY, cw, chipH);
        x -= chipGap;
    }

    // The title, centred, "360" in the accent colour.
    const CGFloat titleSize = MIN(56.0, MAX(30.0, 40.0 * scale));
    NSMutableAttributedString* title = [[NSMutableAttributedString alloc] initWithString:@"Golazo "
        attributes:@{NSFontAttributeName: [UIFont systemFontOfSize:titleSize weight:UIFontWeightBlack], NSForegroundColorAttributeName: UIColor.whiteColor}];
    [title appendAttributedString:[[NSAttributedString alloc] initWithString:@"360"
        attributes:@{NSFontAttributeName: [UIFont systemFontOfSize:titleSize weight:UIFontWeightBlack], NSForegroundColorAttributeName: cyan}]];
    _brand.attributedText = title;
    _brand.textAlignment = NSTextAlignmentCenter;
    _brand.frame = CGRectMake(w * 0.2, chipY + chipH + 2.0 * scale, w * 0.6, titleSize * 1.2);

    // PLAY: a round button in the middle, with two soft rings.
    const CGFloat diameter = MIN(132.0 * scale, h * 0.34);
    _playButton.frame = CGRectMake((w - diameter) / 2.0, CGRectGetMaxY(_brand.frame) + 16.0 * scale, diameter, diameter);
    [_playButton setTitle:@"" forState:UIControlStateNormal];
    [_playButton setImage:[[UIImage systemImageNamed:@"play.fill" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:diameter * 0.36 weight:UIImageSymbolWeightBold]]
                              imageWithTintColor:UIColor.whiteColor renderingMode:UIImageRenderingModeAlwaysOriginal] forState:UIControlStateNormal];
    _playButton.backgroundColor = [UIColor colorWithRed:0.24 green:0.45 blue:1.0 alpha:1];
    _playButton.layer.cornerRadius = diameter / 2.0;
    _playButton.layer.borderWidth = 7.0 * scale;
    _playButton.layer.borderColor = [cyan colorWithAlphaComponent:0.22].CGColor;
    _playButton.layer.shadowColor = [UIColor colorWithRed:0.24 green:0.55 blue:1.0 alpha:1].CGColor;
    _playButton.layer.shadowOpacity = 0.75;
    _playButton.layer.shadowRadius = 26.0 * scale;
    _playButton.layer.shadowOffset = CGSizeZero;
    caption.text = @"แตะเพื่อเล่น";
    caption.textColor = UIColor.whiteColor;
    caption.font = [UIFont systemFontOfSize:MAX(11.0, 15.0 * scale) weight:UIFontWeightBold];
    caption.backgroundColor = UIColor.clearColor;
    caption.frame = CGRectMake(w * 0.3, CGRectGetMaxY(_playButton.frame) + 8.0 * scale, w * 0.4, 20.0 * scale);

    // Bottom: the version and credits, centred, and the tiles above them.
    const CGFloat lineH = 15.0 * scale;
    version.font = [UIFont systemFontOfSize:MAX(8.0, 9.5 * scale) weight:UIFontWeightMedium];
    credit.font = [UIFont systemFontOfSize:MAX(8.0, 9.5 * scale) weight:UIFontWeightBold];
    credit.textColor = cyan;
    const CGFloat vw = ceil([version sizeThatFits:CGSizeMake(w, lineH)].width);
    const CGFloat cw = ceil([credit sizeThatFits:CGSizeMake(w, lineH)].width);
    const CGFloat lineY = h - edgeBottom - lineH;
    version.frame = CGRectMake((w - vw - cw - 8.0 * scale) / 2.0, lineY, vw, lineH);
    credit.frame = CGRectMake(CGRectGetMaxX(version.frame) + 8.0 * scale, lineY, cw, lineH);
    for (UIView* v in @[_donateButton, _contactHint, _heartButton, _playersLabel]) v.frame = CGRectZero;

    const CGFloat tile = MIN(62.0 * scale, (w - edgeX - edgeRight) / 9.5), tileGap = 12.0 * scale;
    const CGFloat rowW = tile * tiles.count + tileGap * (tiles.count - 1);
    const CGFloat tileY = MAX(CGRectGetMaxY(caption.frame) + 6.0 * scale, lineY - 8.0 * scale - tile);
    for (NSUInteger i = 0; i < tiles.count; i++) {
        UIButton* b = tiles[i];
        b.frame = CGRectMake((w - rowW) / 2.0 + (tile + tileGap) * i, tileY, tile, tile);
        b.backgroundColor = [UIColor colorWithWhite:1 alpha:0.07];
        b.layer.borderColor = [UIColor colorWithWhite:1 alpha:0.14].CGColor;
        b.layer.borderWidth = 1;
        b.layer.cornerRadius = 18.0 * scale;
    }
    _keyButton.frame = CGRectZero;
}
