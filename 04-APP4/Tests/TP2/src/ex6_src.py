def parse_prix(s):
    return int(float(s) * 100)

def soustotal(lines):
    return sum(qty * parse_prix(price) for _, qty, price in lines)

def reduction(prix, pourcent):
    pct = min(pourcent, 100)
    return prix * pourcent // 100

def taxe(amount, rate):
    return round(amount * rate / 100)

def recu(lines, discount_pct, tax_pct):
    sub = soustotal(lines)
    after = sub - reduction(sub, discount_pct)
    return after + taxe(after, tax_pct)
