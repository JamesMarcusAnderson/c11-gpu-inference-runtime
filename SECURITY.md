# Security Policy

## Supported versions

Only the latest release is supported with security fixes. The current
release is **v0.10.0** (see the `VERSION` file in this repository).

## Reporting a vulnerability

Please report security issues privately by email:

**jamesmarcusanderson@protonmail.com**

Do not open a public issue for a vulnerability. Include:

- a description of the issue and its impact,
- the version / commit you tested,
- reproduction steps or a proof of concept, if you have one,
- the platform and compiler involved.

You will get an acknowledgement, and a fix or a reasoned response
once the report has been verified. Please give a reasonable window
for a fix before any public disclosure.

## Scope notes

Verum loads GGUF model files and dlopens GPU backend modules at
runtime. Malformed model files, backend-loading paths, and the
self-improvement tooling in this repository are all in scope for
reports. Crashes reachable from a crafted model file count as
security issues, not ordinary bugs.
