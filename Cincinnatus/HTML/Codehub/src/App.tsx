import { useState } from "react";
import { PostForm } from "./components/PostForm";
import { PostList } from "./components/PostList";
import { initialPosts } from "./data/posts";
import type { Post } from "./types/Post";

export default function App() {
  const [posts, setPosts] = useState<Post[]>(initialPosts);

  const handleCreatePost = (post: Omit<Post, "likes">) => {
    setPosts((currentPosts) => [
      ...currentPosts,
      {
        ...post,
        likes: 0,
      },
    ]);
  };

  const handleLikePost = (index: number) => {
    setPosts((currentPosts) =>
      currentPosts.map((post, currentIndex) =>
        currentIndex === index
          ? { ...post, likes: post.likes + 1 }
          : post
      )
    );
  };

  const handleCopyCode = async (code: string) => {
    await navigator.clipboard.writeText(code);
    alert("Codigo copiado");
  };

  return (
    <main className="app">
      <header className="titulo">
        <p className="eyebrow">CODEHUB · COMUNIDAD</p>
        <h1>Ideas que se comparten.</h1>
        <p className="subtitulo">
          Publica fragmentos, comparte lo que estás construyendo y encuentra inspiración en la comunidad.
        </p>
      </header>

      <section className="formulario">
        <div className="formulario-intro">
          <p className="eyebrow">TU APORTE</p>
          <h2>Comparte algo útil</h2>
          <p>Un ejemplo claro puede ayudar a alguien a resolver su próximo reto.</p>
        </div>
        <PostForm onCreatePost={handleCreatePost} />
      </section>

      <section className="posts">
        <div className="posts-heading">
          <div>
            <p className="eyebrow">DE LA COMUNIDAD</p>
            <h2>Publicaciones recientes</h2>
          </div>
          <span>{posts.length} {posts.length === 1 ? "publicación" : "publicaciones"}</span>
        </div>
        <PostList
          posts={posts}
          onLikePost={handleLikePost}
          onCopyCode={handleCopyCode}
        />
      </section>
    </main>
  );
}
