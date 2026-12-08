from ex1_src import *
from ex2_src import *
from ex3_src import *
from ex4_src import *
from ex5_src import *
from ex6_src import *
from hypothesis import given, strategies as st

@given (st.lists(st.integers()),st.integers(min_value=0))
def test_ex_1(xs, n):
    print(f"Essai avec {xs}\n   et n={n}")
    result = derniers(xs, n)
    assert( len(result) == min( n, len(xs) ) )

@given (st.text())
def invertiton () :
    print(f"Essai avec {l}")
    assert( miroir( miroir(l) ) == l )

def test_ex_2():
    print(f"Essai avec {l}")
    assert( len( miroir(l) ) == len(l) )
    invertiton()
    assert( set( miroir(l) ) == set(l) )

def test_ex_3():
    pass

def test_ex_4():
    pass

def test_ex_5():
    pass

def test_ex_6():
    pass



test_ex_1()
test_ex_2()
test_ex_3()
test_ex_4()
test_ex_5()
test_ex_6()