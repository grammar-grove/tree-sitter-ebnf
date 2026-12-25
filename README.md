# tree-sitter-ebnf

[![CI](https://github.com/grammar-grove/tree-sitter-ebnf/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-ebnf/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for EBNF, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Taken from `crates/tree-sitter-ebnf` of [RubixDev/ebnf](https://github.com/RubixDev/ebnf), with the history of that directory only. The rest of that
repository is GPL-3.0 and none of it is included. Upstream changes are
merged in by hand; the [polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Scope

ISO/IEC 14977. Other notations called EBNF (W3C `::=`, PEG, `..` ranges, `.ebnf` files of parser generators such as
TatSu) are different languages and give errors.

## Limitations

- Concatenation is written `,`. A meta identifier may hold spaces, so `a b` is one name, not a missing comma. A name
  split across lines is not joined.
- Comments do not nest: `(*` inside a comment is plain text, as in the many files that describe the comment syntax in
  a comment. Nesting them would change how those parse.
- Each `(*` with no closing `*)` anywhere after it is scanned to the end of the file, so input with thousands of them
  parses slowly.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

[MIT](LICENSE), with the upstream author's copyright retained.
