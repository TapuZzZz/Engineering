

def main():
    print("Select mode:")
    print("1: Encode")
    print("2: Decode")

    while(True):
        mode = input()

        if (mode == "1"):
            encoder()
            break

        elif (mode == "2"):
            decoder()
            break

        else:
            print("Input Error")


def encoder():
    print("running encoder")


def decoder():
    print("running decoder")


if __name__ == "__main__":
    main()