---
name: codestyle-mcp
description: 维护 UE5 C++ 源码、Doxygen 接口注释和 API 网页时使用。通过 WinyunqCodeSytle MCP 选择工程、定位符号、提交修改和导出文档。
---

# WinyunqCodeSytle MCP

## 从任务直接发起调用

工程或插件已指定时，在已连接的 MCP 上调用 `Configure(action="select_project", project="工程或插件根目录")`。返回 `selected` 后，直接调用 `Read`、`Write`、`Delete` 或导出网页。工程未指定时，使用当前选中的工程。`--project` 设定服务启动时的默认工程。调用里的 `target` 由调用方根据任务或源码定位。只有工程或符号查找后仍有多个合理候选，才问用户要选哪一个。

## 定位符号

有重载时，用 `Read(query="类名::函数名")` 取候选，再将候选的完整签名或索引 ID 传给 `target`。读该重载的实现用 `view="definition"`，找引用位置用 `view="references"`。用 `path` 区分同名符号时，填**声明所在的文件**，即使要读的是另一文件里的定义。一次调用同时给出 `target` 和 `name` 时，以 `target` 为准。

## 提交修改

`Write` 一次调用直接写入。`applied` 表示改动已写入。按 `diff` 的 `removed`、`added` 索引检查实际增删的源码片段，索引从 0 开始。`unchanged` 表示没有改动。

修改已有函数的实现时，用 `Write(kind="code", target=函数, body=修改后的完整函数体)`。移除或替换现有调用时，`target` 填包含该调用的函数。工具从 Doxygen 范围和源码词法确定函数体边界，边界无法由源码唯一确定时才使用 Clang 定位。新增成员时，以类为 `target`，传 `kind="member"` 和 `declaration`。

## 修改 Doxygen 注释

`@brief` 写用途，`@param` 和 `@return` 写调用者需要知道的输入和结果。实际调用前提和完成后的保证分别写在 `@pre` 和 `@post`。引用接口时用 `@ref` 加完整限定名。

用 `Read(target=..., view="documentation")` 查看已有内容。`Write(kind="comment", target=..., fields=...)` 支持 `brief` 和 `params`，如 `fields={"params":{"参数名":"新说明"}}`。只传要改的字段，正文不带 Doxygen 标签。位置默认在声明前，改定义处的注释用 `part="definition"`。写正文时使用 [informative-code-comments](../informative-code-comments/SKILL.md)。

`Write` 的结构化字段拒绝空正文。删除整段注释时，用 `Delete(kind="comment", target=...)` 生成预览。如果只是移除已经不在签名里的 `@param`，用 `Delete(kind="comment", target=..., fields={"params":["旧参数名"]})`。仍在签名中的参数会被拒绝。

## 删除源码或符号

**符号删除省略 `action` 会尝试直接写入。** 想先看能否删除，明确调用 `Delete(action="preview", kind="symbol", target=...)`，批量删除则传 `targets`。成功预览返回 `plan` 和空的 `remaining_references`。返回 `referenced` 时，从 `remaining_references` 找出仍引用目标的位置。

按原文删除代码片段用 `Delete(action="preview", kind="code", path=..., old_code=..., reason=...)`。此类预览返回 `approval_required=true`。`apply` 会在服务启动时指定的 `--approval-dir` 中查找该计划的批准记录。未找到记录时直接返回 `Local approval is required`，不会发起审批通知。

提交预览用 `Delete(action="apply", plan="返回的计划 ID")`，只传这两个字段。新的删除预览或切换到另一工程会清掉上一份计划。目标文件在提交前有任何字节变化，都要重新预览。放弃当前删除计划用 `Configure(action="abort")`。

用户已要求落盘的修改直接调用 MCP。服务在调用时检查工程写入授权。工具拒绝时，说明实际被拒绝的操作与原因，并继续完成能独立执行的步骤。

## 导出 API 网页

`Configure(action="generate_website", audience="user")` 按项目配置选取公开头文件。按源码标记筛选时，在面向用户的声明前使用 `@ProductDocument`。要让调用者在网页上看到一条接口约定，把它写到导出范围内的声明处。开发者版用 `audience="developer"`，省略则导出两版。
