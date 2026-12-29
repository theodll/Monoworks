package org.monoworks.tools

import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase

object DatabaseFactory {
    
    val database by lazy {
        val host = System.getenv("DB_HOST") ?: "localhost"
        val port = System.getenv("DB_PORT") ?: "5432"
        val database = System.getenv("DB_NAME") ?: "monoworks"

        R2dbcDatabase.connect(
            url = "r2dbc:postgresql://$host:$port/$database",
            user = System.getenv("DB_USER"),
            password = System.getenv("DB_PASSWORD")
        )
    }
    
}