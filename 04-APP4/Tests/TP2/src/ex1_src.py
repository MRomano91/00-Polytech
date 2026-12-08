def derniers (xs, n):
    if n <= 0 :
        return []
    elif len(xs) < n:
        return xs
    return xs[-n:]