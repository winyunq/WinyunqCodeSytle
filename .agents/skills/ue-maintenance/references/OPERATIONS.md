# 原生 MCP 调用

工具名称由宿主加命名空间，业务名为 `Read`、`Write`、`Delete` 和 `Configure`。

```json
{"query":"Normalize"}
```

得到符号后可用 `name` 或 `target` 定位。`view` 支持 `declaration`、`definition`、`documentation`、`members` 和 `references`。

```json
{"kind":"comment","target":"A::Normalize","fields":{"brief":"返回归一化的输入。"}}
```

源码修改和删除的提交方式以 [codestyle-mcp](../../codestyle-mcp/SKILL.md) 为准。

网页使用 `Configure(action=generate_website)`。
