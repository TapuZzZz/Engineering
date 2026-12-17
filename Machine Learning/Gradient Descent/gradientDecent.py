import numpy as np

def f(w):
    return 1.3 * w**4 + 2.9 * w**3 + 0.5 * w**2 + 0.3

def df(w):
    return 5.2 * w**3 + 8.7 * w**2 + w

def GD(w_start, epoch_num, epsilon, alpha):
    w = w_start

    for epoch in range(epoch_num):
        gradient = df(w)

        if np.abs(gradient) <= epsilon:
            break
        w = w - alpha * gradient
    
    print(f"Iterations      : {epoch}")
    print(f"Final gradient  : {gradient:.8f} (target <= {epsilon})")
    print(f"x_min           : {w:.6f}")
    print(f"y_min           : {f(w):.6f}")

    return w, f(w)

GD(w_start=-2, epoch_num=1000, epsilon=0.00001, alpha=0.1)