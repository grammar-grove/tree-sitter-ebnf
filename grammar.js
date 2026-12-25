module.exports = grammar({
  name: "ebnf",

  // A terminal needs one character of lookahead past `\"` to tell an escaped quote from a final backslash. ~keep
  externals: ($) => [$.terminal],

  extras: ($) => [/ |\n|\t|\r/, $.comment],

  rules: {
    syntax: ($) => repeat1($.syntax_rule),

    // ISO/IEC 14977 lets a meta identifier hold spaces; concatenation is written `,`. ~keep
    identifier: ($) => /[a-zA-Z][a-zA-Z0-9_]*([ \t]+[a-zA-Z0-9_]+)*/,
    integer: ($) => /[0-9]+/,
    // `(*`, then anything in which no `*` is followed by `)`, then `*)`. ~keep
    comment: ($) => /\(\*([^*]|\*+[^*)])*\*+\)/,
    special_sequence: ($) => /\?[^?]*\?/,

    syntax_rule: ($) =>
      seq(field("name", $.identifier), "=", field("definition", optional($._expression)), choice(";", ".")),

    _expression: ($) => choice($._atom, $.binary_expression, $.group),
    _atom: ($) => choice($.identifier, $.terminal, $.special_sequence),
    binary_expression: ($) =>
      choice(
        // An alternative of a definitions list may be empty, so both operands are optional. ~keep
        prec.left(
          1,
          seq(
            field("left", optional($._expression)),
            field("operator", choice("|", "/", "!")),
            field("right", optional($._expression)),
          ),
        ),
        ...[
          [$._expression, ",", $._expression],
          [$._expression, "-", optional($._expression)],
          [$.integer, "*", $._expression],
        ].map(([left, op, right], index) =>
          prec.left(index + 2, seq(field("left", left), field("operator", op), field("right", right))),
        ),
      ),
    group: ($) =>
      choice(
        seq("[", optional($._expression), "]"),
        seq("{", optional($._expression), "}"),
        // The alternative bracket symbols of ISO/IEC 14977. ~keep
        seq("(/", optional($._expression), "/)"),
        seq("(:", optional($._expression), ":)"),
        seq("(", optional($._expression), ")"),
      ),
  },
});
