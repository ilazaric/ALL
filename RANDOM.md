# random stuff

## useful apt repos

`sudo add-apt-repository ppa:ubuntu-toolchain-r/test`

## install rust

`curl --proto '=https' --tlsv1.2 https://sh.rustup.rs -sSf | sh`

## install emacs rust-mode

https://github.com/rust-lang/rust-mode
`package-install rust-mode`

## cmake stuff

https://cliutils.gitlab.io/modern-cmake/chapters/intro/installing.html



what if functions could return different types

A|B|C fn();

references and values are kinda weird

rvo?

return deduction?

same type but different return path?

Left(Node)|Right(Node)|Empty traverse();

left:Node | right:Node | empty:void traverse();

to just pass it up `return traverse();`

to access it, a match statement/expression?
would still prefer to be able to do rvo on some of them
but how does that even work

```
match (traverse()) {
  left => return
}
```

how would one be generic over labels?

```
A|B fn();
-->
void fn(A* __A_ret, B* __B_ret);

match fn() {
  A a => ?
  B b => ?
}
```

hmm
one approach is multiple sret ptrs
that feels heavy/bloated though
we eventually only use one of them

i also need to jmp to correct instruction addr

## git stuff

slow `git status` ?
maybe do `for mod in $(ls submodules | grep -v -e build- -e generate- -e linux-patch); do git config submodule.submodules/$mod.ignore dirty; done`
also `GIT_TRACE_PERFORMANCE=1 git status`

so pushing new branch just works: `git config --global push.autoSetupRemote true`

### sign with ssh key

```
$ git config gpg.format ssh
$ git config user.signingkey <PATH-TO-PUBLIC-KEY>
$ git config commit.gpgsign true # otherwise do `git commit -S` every time
```

^ relevant for gcc forge

## podman repo

```
podman run \
       -it --rm --hostname dev \
       --mount type=bind,src=/opt,dst=/opt,ro \
       --mount type=bind,src=/home/ilazaric/repos/ALL,dst=/home/ilazaric/repos/ALL,ro \
       --mount type=tmpfs,tmpfs-size=1G,dst=/home/ilazaric/repos/ALL/build,notmpcopyup \
       --mount type=tmpfs,tmpfs-size=1G,dst=/home/ilazaric/repos/ALL/submodules/objdir,notmpcopyup \
       --mount type=tmpfs,tmpfs-size=128M,dst=/home/ilazaric/repos/ALL/ivl/thomson \
       --workdir /home/ilazaric/repos/ALL \
       --env PATH="/opt/GCC-release/bin:/bin:/usr/bin" \
       ubuntu:26.04
```

## apt

to disable asking for random stuff (like tzdata): `DEBIAN_FRONTEND=noninteractive`

## human readable tar

```
sudo apt install golang-go
go install golang.org/x/exp/cmd/txtar@latest
export PATH="/home/ilazaric/go/bin:$PATH"
```

```
$ tree
.
|-- dir
|   `-- bar
`-- foo

2 directories, 2 files
$ cat foo
1 2 3
$ cat dir/bar
a b c
$ txtar . < /dev/null # asks for comment on stdin
-- dir/bar --
a b c
-- foo --
1 2 3
```
