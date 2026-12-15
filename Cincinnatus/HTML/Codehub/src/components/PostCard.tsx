import type { Post } from "../types/Post";

type PostCardProps = {
  post: Post;
  onLike: () => void;
  onCopy: () => void;
};

export function PostCard({ post, onLike, onCopy }: PostCardProps) {
  return (
    <article className="post">
      <div className="post-content">
        <h3>{post.titulo}</h3>
        <p>{post.descripcion}</p>
        <pre><code>{post.codigo}</code></pre>
      </div>

      <div className="botones">
        <button className="copiar" type="button" onClick={onCopy} aria-label={`Copiar código de ${post.titulo}`}>
          <span aria-hidden="true">▣</span> Copiar código
        </button>
        <button className="like" type="button" onClick={onLike} aria-label={`Dar me gusta a ${post.titulo}`}>
          <span aria-hidden="true">♥</span> {post.likes}
        </button>
      </div>
    </article>
  );
}
