    // Golazo 360 touch style C: a white icon of what the button does, drawn in a 24-unit box.
    UIBezierPath* GolazoIcon(const char* name)
    {
        UIBezierPath* p = [UIBezierPath bezierPath];
        auto line = [&](CGFloat x0, CGFloat y0, CGFloat x1, CGFloat y1) { [p moveToPoint:CGPointMake(x0, y0)]; [p addLineToPoint:CGPointMake(x1, y1)]; };
        auto poly = [&](std::initializer_list<CGPoint> pts) { bool first = true; for (CGPoint q : pts) { if (first) [p moveToPoint:q]; else [p addLineToPoint:q]; first = false; } };
        auto dot = [&](CGFloat x, CGFloat y, CGFloat r) { [p appendPath:[UIBezierPath bezierPathWithOvalInRect:CGRectMake(x - r, y - r, r * 2, r * 2)]]; };
        if (!name) return p;
        if (!std::strcmp(name, "pass")) { dot(5, 15, 1.6); dot(19, 9, 2.2); line(7.6, 13.9, 16.2, 10.2); poly({{13.3, 8.9}, {16.3, 10.1}, {15, 13.1}}); }
        else if (!std::strcmp(name, "lob")) { [p moveToPoint:CGPointMake(4, 18.5)]; [p addCurveToPoint:CGPointMake(19.5, 15) controlPoint1:CGPointMake(6.5, 6) controlPoint2:CGPointMake(16.5, 6)];
                                             poly({{16.6, 13.4}, {19.6, 15.3}, {20.9, 12.2}}); dot(4, 19.2, 1.2); }
        else if (!std::strcmp(name, "shoot")) { poly({{9, 4.5}, {21, 4.5}, {21, 17.5}, {9, 17.5}}); line(2.5, 13.5, 7, 13.5); line(3.5, 10, 7, 10); line(4.5, 16.8, 7, 16.8); dot(13.5, 11, 2.4); }
        else if (!std::strcmp(name, "through")) { dot(9, 5, 1.8); dot(9, 19, 1.8); line(3, 12, 20, 12); poly({{16.5, 8.5}, {20, 12}, {16.5, 15.5}}); }
        else if (!std::strcmp(name, "sprint")) { poly({{5, 6}, {11, 12}, {5, 18}}); poly({{12, 6}, {18, 12}, {12, 18}}); }
        else if (!std::strcmp(name, "special")) { poly({{12, 2.5}, {14.3, 9.1}, {21, 9.5}, {15.7, 13.7}, {17.5, 20.3}, {12, 16.5}, {6.5, 20.3}, {8.3, 13.7}, {3, 9.5}, {9.7, 9.1}}); [p closePath]; }
        else if (!std::strcmp(name, "modifier")) { line(4, 8, 18, 8); poly({{15, 5}, {18, 8}, {15, 11}}); line(20, 16, 6, 16); poly({{9, 13}, {6, 16}, {9, 19}}); }
        else if (!std::strcmp(name, "manual")) { dot(12, 12, 6); line(12, 3, 12, 7); line(12, 17, 12, 21); line(3, 12, 7, 12); line(17, 12, 21, 12); }
        return p;
    }
