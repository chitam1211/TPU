# Sinh lai toan bo 58 testbench tung lenh (ghi de Verify/matrix/sv/<lenh>/tb_*.sv).
import gen_ew, gen_mac, gen_ls, gen_misc

if __name__ == "__main__":
    files = gen_ew.generate() + gen_mac.generate() + gen_ls.generate() + gen_misc.generate()
    for f in files:
        print(f)
    print("Da sinh %d testbench" % len(files))
