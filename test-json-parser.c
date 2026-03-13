// Filename - test-json-parser.c

#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <tree_sitter/api.h>

// Declare the `tree_sitter_json` function, which is
// implemented by the `tree-sitter-json` library.
const TSLanguage *tree_sitter_json(void);

void extract_pairs(TSNode node, const char *source, int *first) {

    if (strcmp(ts_node_type(node), "pair") == 0) {

        TSNode key = ts_node_named_child(node, 0);
        TSNode value = ts_node_named_child(node, 1);

        uint32_t k_start = ts_node_start_byte(key);
        uint32_t k_end = ts_node_end_byte(key);

        uint32_t v_start = ts_node_start_byte(value);
        uint32_t v_end = ts_node_end_byte(value);

        if (strcmp(ts_node_type(key), "string") == 0) {
            k_start++;
            k_end--;
        }

        if (strcmp(ts_node_type(value), "string") == 0) {
            v_start++;
            v_end--;
        }

        if (!(*first)) {
            printf(",\n");
        }

        *first = 0;

        printf("    {\n");
        printf("      \"name\": \"%.*s\",\n", k_end - k_start, source + k_start);
        printf("      \"value\": \"%.*s\"\n", v_end - v_start, source + v_start);
        printf("    }");
    }

    uint32_t count = ts_node_child_count(node);

    for (uint32_t i = 0; i < count; i++) {
        extract_pairs(ts_node_child(node, i), source, first);
    }
}

int main() {
  // Create a parser.
  TSParser *parser = ts_parser_new();

  // Set the parser's language (JSON in this case).
  ts_parser_set_language(parser, tree_sitter_json());

  // Build a syntax tree based on source code stored in a string. // this is where your code lies
  const char *source_code = "{\"name\": \"Alice\", \"age\": 25}";
  TSTree *tree = ts_parser_parse_string(
    parser,
    NULL,
    source_code,
    strlen(source_code)
  );

  // Get the root node of the syntax tree.
  TSNode root_node = ts_tree_root_node(tree);

  // Inspect some nodes and print their types/counts instead of asserting. // this changes to support the format
  uint32_t root_child_count = ts_node_child_count(root_node);
  printf("root node type: %s\n", ts_node_type(root_node));
  printf("root child_count: %u\n", root_child_count);

  for (uint32_t i = 0; i < root_child_count; i++) {
    TSNode child = ts_node_child(root_node, i);
    printf(" child[%u] type: %s (named: %s)\n", i, ts_node_type(child), ts_node_is_named(child) ? "yes" : "no");
  }

  // Print the syntax tree as an S-expression.
  char *string = ts_node_string(root_node);
  // printf("Syntax tree: %s\n", string);
  int first = 1;

  printf("{\n");
  printf("  \"language\": \"json\",\n");
  printf("  \"objects\": [\n");

  extract_pairs(root_node, source_code, &first);

  printf("\n  ]\n");
  printf("}\n");

  // Free all of the heap-allocated memory.
  free(string);
  ts_tree_delete(tree);
  ts_parser_delete(parser);
  return 0;
}
