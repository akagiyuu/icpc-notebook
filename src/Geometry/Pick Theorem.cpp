long long on_border(const vector<P>& poly){
    long long res = 0;
    int i, j, n = poly.size();
    for (i = 0, j = n - 1; i < n; j = i++)
        res += gcd(abs(poly[i].x - poly[j].x), abs(poly[i].y - poly[j].y));
    return res;
}
long long on_interior(const vector<P>& poly){
    int n = poly.size();
    if (n < 3) return 0;
    long long area2 = 0;
    for (int i = 0, j = n - 1; i < n; j = i++)
        area2 += poly[j].x * poly[i].y - poly[j].y * poly[i].x;
    return (2 + abs(area2) - on_border(poly)) >> 1;
}
