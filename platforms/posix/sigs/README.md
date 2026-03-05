# POSIX platform signatures

To prepare an IDA FLIRT signature database for use with `bias` use
the following procedure:

```sh
zipsig -d <sigs>.sig
gzip <sigs>.sig
cp <sigs>.sig.gz /path/to/data/platforms/posix/sigs/<lib>/<sigs>.sig.gz
```
