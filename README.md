# astroid cyclic extension reproducer

This is a small reproducer for astroid/pylint crashes caused by inspecting a
runtime container with a cycle.

Build the extension:

```sh
make
```

Verify that CPython imports the module and sees the cycle:

```sh
python -c "import tinycycle; print(tinycycle.cyclic is tinycycle.cyclic['self'])"
```

Run pylint against the import target:

```sh
python -m pylint --persistent=no --extension-pkg-whitelist=tinycycle target.py
```

With astroid 4.0.4, this crashes with `RecursionError` wrapped as a pylint
`astroid-error`. With astroid patched to detect cyclic containers in
`const_factory`, it should only emit normal lint messages.
