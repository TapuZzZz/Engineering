class SciCalc {
    sin(x) {
        return Math.sin(x);
    }

    cos(x) {
        return Math.cos(x);
    }

    log(x) {
        if (x <= 0) {
            throw new Error("log works only on positive numbers");
        }
        return Math.log10(x);
    }

    pow(base, exponent) {
        return Math.pow(base, exponent);
    }
}

module.exports = SciCalc;