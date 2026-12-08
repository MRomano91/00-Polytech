def palindrome(s):
    h = len(s) // 2
    return s[:h] == s[h:][::-1]
